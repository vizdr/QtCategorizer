#include "QtClassifierSSKA.h"
#include "stdafx.h"

void QtClassifierSSKA::on_pushButton_AddNewCategory_pressed()
{
    m_addEditForm.setWindowFlag(Qt::Window);    
    m_addEditForm.show();
}


void QtClassifierSSKA::SetTreeView1Model(QStandardItemModel* model)
{
    ui.treeView1->setModel(model);
    m_ptrTreeViewModel = model;
}


void QtClassifierSSKA::SetSlots()
{          
    // reserved example: QObject::connect(m_ptrSelectionModel, SIGNAL(selectionChanged(const QItemSelection&, const QItemSelection&)), this, SLOT(ReactOnSelection(const QItemSelection&, const QItemSelection&)));

    QObject::connect(m_ptrSelectionModel, SIGNAL(currentChanged(const QModelIndex&, const QModelIndex&)), this, SLOT(ReactOnCurrent(const QModelIndex&, const QModelIndex&)));
    QObject::connect(ui.treeView1, SIGNAL(doubleClicked(const QModelIndex&)), this, SLOT(ReactOnActivated(const QModelIndex&)));

    // reserved example, only for debug, the press of Enter key is hundled by Edittrigger 
    QObject::connect(this->m_key, SIGNAL(notifyEnter()), this, SLOT(OnEnterPressed()));

    QObject::connect(m_ptrTreeViewModel, SIGNAL(dataChanged(const QModelIndex&, const QModelIndex&)), this, SLOT(OnDataChanged(const QModelIndex&, const QModelIndex&)));

    // Reserved example: QObject::connect(m_ptrSelectionModel, SIGNAL(modelChanged(QAbstractItemModel*)), this, SLOT(ReactOnSelectionModelChanged(QAbstractItemModel*)));
}

void QtClassifierSSKA::ReactOnCurrent(const QModelIndex& curr, const QModelIndex& prev)
{
    QVariant previousCategory{};
    //  prevent edit category in treeview
    QVariant currentCategory = curr.parent().isValid() ? curr.parent().data() : curr.data();
    if (prev.isValid())
    {
        previousCategory = prev.parent().isValid() ? prev.parent().data() : prev.data();
    }
    else
    {
        previousCategory = currentCategory;
    }
    if (!curr.parent().isValid())
    {
        ui.treeView1->setEditTriggers(QAbstractItemView::NoEditTriggers);
    }
    else
    {
        ui.treeView1->setEditTriggers(QAbstractItemView::DoubleClicked);
    }

    m_addEditForm.SetCurrentCategory(currentCategory.toString());

    // Replace edited keyword if category found and further item selected without pressing of key enter
    m_itemAfterEdit = ui.treeView1->model()->data(prev).toString();
    if ((m_itemAfterEdit != m_itemBeforeEdit) && (m_isEditing) && (prev.parent().isValid()))
    {
        m_addEditForm.SetEditedData(m_itemBeforeEdit, m_itemAfterEdit, previousCategory.toString(), prev.row(), prev.column());
        statusBarLabel->setText("Edited: Category:" + previousCategory.toString() + " before: " + m_itemBeforeEdit +" after: " + m_itemAfterEdit);
        m_isEditing = false;
    }
    else if ((m_itemAfterEdit != m_itemBeforeEdit) && (!prev.parent().isValid()))
    {        
        statusBarLabel->setText("To update or add Category press Add Edit Category to open new dialog!");
    }
}

void QtClassifierSSKA::ReactOnActivated(const QModelIndex& in)
{
    m_itemBeforeEdit = ui.treeView1->model()->data(in).toString();
    m_isEditing = true;
}

void QtClassifierSSKA::on_pushButton_SaveEdited_pressed()
{
    
    m_addEditForm.on_pushButton_ExportCSV_pressed();
}


QtClassifierSSKA::QtClassifierSSKA(QWidget *parent)
    : QMainWindow(parent)
    , m_addEditForm{}
    , m_itemBeforeEdit{""}
    , m_itemAfterEdit{""}
    , m_isEditing{false}
    , m_key{ new KeyEnterReceiver() }
    , m_ptrTreeViewModel{nullptr}
    , m_ptrSelectionModel{new QItemSelectionModel()}
{
    ui.setupUi(this);
    statusBarLabel = new QLabel(this);
    ui.statusBar->addWidget(statusBarLabel);
    ui.treeView1->installEventFilter(m_key);
}

// Reserved example of slots
//void QtClassifcatorSSKA::ReactOnSelection(const QItemSelection& curr, const QItemSelection& prev)
//{
//    if (curr[0].isValid())
//    {
//        QModelIndexList cur = curr[0].indexes();
//        QVariant first = cur[0].data();
//        QVariant second = cur[1].data();
//        QVariant third = cur[2].data();       
//    }    
//}
// 
//void QtClassifcatorSSKA::ReactOnSelectionModelChanged(QAbstractItemModel* selModel)
//{
//
//}

// Reserved example, for debug only and does not affect on the current data-logic
void QtClassifierSSKA::OnEnterPressed()
{
    QModelIndex currInd = ui.treeView1->currentIndex();
    QVariant sel_map = ui.treeView1->selectionModel()->model()->data(currInd);
    ui.treeView1->update(currInd);
    QMap<int, QVariant> map = ui.treeView1->model()->itemData(currInd);
}

void  QtClassifierSSKA::OnDataChanged(const QModelIndex& start, const QModelIndex& end)
{
    QModelIndex currInd = ui.treeView1->currentIndex();
    QVariant newData = m_ptrTreeViewModel->data(start, Qt::DisplayRole);
    m_ptrTreeViewModel->setData(start, newData );
    traverseModel(m_ptrTreeViewModel);
    m_addEditForm.SetEditedData(m_itemBeforeEdit, newData.toString(), currInd.parent().data().toString(), currInd.row(), currInd.column());

}

void QtClassifierSSKA::traverseModel(const QAbstractItemModel* model, const QModelIndex& parent, int depth)
{
    int rowCount = model->rowCount(parent);
    int columnCount = model->columnCount(parent);
    QString keywords = "";
    for (int row = 0; row < rowCount; ++row)
    {
        for (int col = 0; col < 3; col++)
        {
            QModelIndex index = model->index(row, col, parent); // usually column 0 for trees
            if (index.isValid())
            {
                // Print with indentation for tree structure with 3 columns
                QString indent(depth * 2, ' ');

                if (depth == 0 && col == 0)
                {
                    qDebug() << indent << "Row:" << row << "Data:" << model->data(index).toString();
                }

                if (col < 3 && depth > 0)
                {
                    keywords += (model->data(index).toString());
                    if (col < 2)
                    {
                        keywords += '|';
                    }                   
                   if (col == 2)
                    {
                        qDebug() << indent << "Row:" << row << "Data:" << keywords;
                        keywords = "";
                    }
                }                               
                // Recursive call to traverse children to view model in debug mode
                QtClassifierSSKA::traverseModel(model, index, depth + 1);
            }
        }
    }
}

void QtClassifierSSKA::InitializeTreeViewModel(const QtCsvFileReader& reader)
{
    QList<QString>* categoryList = reader.GetCategoryList();
    int categoriesCount = categoryList->count();
    m_ptrTreeViewModel = new QStandardItemModel(categoriesCount, 3);    

    for (int nTopRow = 0; nTopRow < categoriesCount; ++nTopRow)
    {
        QModelIndex  index = m_ptrTreeViewModel->index(nTopRow, 0);
        QString categoryToInsert = categoryList->at(nTopRow);
        m_ptrTreeViewModel->setData(index, categoryToInsert);
        m_ptrTreeViewModel->insertRows(0, reader.GetRowsCountForCategory(categoryToInsert), index);
        m_ptrTreeViewModel->insertColumns(0, 3, index);
        for (int nRow = 0; nRow < reader.GetRowsCountForCategory(categoryToInsert); ++nRow)
        {
            for (int nCol = 0; nCol < 3; ++nCol)
            {
                QString keyword = reader.GetKeywordForCategory(nRow, nCol, categoryToInsert);
                // To check current position: QString  strPos = QString("%1,%2").arg(nRow).arg(nCol);
                m_ptrTreeViewModel->setData(m_ptrTreeViewModel->index(nRow, nCol, index), keyword);
            }
        }
    }

    m_ptrTreeViewModel->setHorizontalHeaderLabels(QtDataSource::s_Headers);
    
    QtClassifierSSKA::SetTreeView1Model(m_ptrTreeViewModel);
    m_ptrSelectionModel->setModel(m_ptrTreeViewModel);
    ui.treeView1->setSelectionModel(m_ptrSelectionModel);
    ui.treeView1->setSelectionMode(QAbstractItemView::SingleSelection);
    ui.treeView1->setEditTriggers(QAbstractItemView::AnyKeyPressed | QAbstractItemView::DoubleClicked);
    QtClassifierSSKA::SetSlots();

}


