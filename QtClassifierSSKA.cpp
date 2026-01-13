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
    connect(m_ptrSelectionModel, &QItemSelectionModel::currentChanged,
            this, &QtClassifierSSKA::ReactOnCurrent);
    connect(ui.treeView1, &QTreeView::doubleClicked,
            this, &QtClassifierSSKA::ReactOnActivated);

    // reserved example, only for debug, the press of Enter key is handled by EditTrigger
    connect(m_key, &KeyEnterReceiver::notifyEnter,
            this, &QtClassifierSSKA::OnEnterPressed);

    connect(m_ptrTreeViewModel, &QStandardItemModel::dataChanged,
            this, &QtClassifierSSKA::OnDataChanged);
}

void QtClassifierSSKA::ReactOnCurrent(const QModelIndex& current, const QModelIndex& previous)
{
    QVariant previousCategory{};
    //  prevent edit category in treeview
    QVariant currentCategory = current.parent().isValid() ? current.parent().data() : current.data();
    if (previous.isValid())
    {
        previousCategory = previous.parent().isValid() ? previous.parent().data() : previous.data();
    }
    else
    {
        previousCategory = currentCategory;
    }
    if (!current.parent().isValid())
    {
        ui.treeView1->setEditTriggers(QAbstractItemView::NoEditTriggers);
    }
    else
    {
        ui.treeView1->setEditTriggers(QAbstractItemView::DoubleClicked);
    }

    m_addEditForm.SetCurrentCategory(currentCategory.toString());

    // Replace edited keyword if category found and further item selected without pressing of key enter
    m_itemAfterEdit = ui.treeView1->model()->data(previous).toString();
    if ((m_itemAfterEdit != m_itemBeforeEdit) && (m_isEditing) && (previous.parent().isValid()))
    {
        m_addEditForm.SetEditedData(m_itemBeforeEdit, m_itemAfterEdit, previousCategory.toString(), previous.row(), previous.column());
        statusBarLabel->setText("Edited: Category:" + previousCategory.toString() + " before: " + m_itemBeforeEdit +" after: " + m_itemAfterEdit);
        m_isEditing = false;
    }
    else if ((m_itemAfterEdit != m_itemBeforeEdit) && (!previous.parent().isValid()))
    {
        statusBarLabel->setText("To update or add Category press Add Edit Category to open new dialog!");
    }
}

void QtClassifierSSKA::ReactOnActivated(const QModelIndex& index)
{
    m_itemBeforeEdit = ui.treeView1->model()->data(index).toString();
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

QtClassifierSSKA::~QtClassifierSSKA()
{
    delete m_key;
    delete m_ptrTreeViewModel;
    delete m_ptrSelectionModel;
}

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
        for (int col = 0; col < QtDataSource::COLUMN_COUNT; col++)
        {
            QModelIndex index = model->index(row, col, parent);
            if (index.isValid())
            {
                // Print with indentation for tree structure
                QString indent(depth * 2, ' ');

                if (depth == 0 && col == QtDataSource::COL_BENEFICIARY)
                {
                    qDebug() << indent << "Row:" << row << "Data:" << model->data(index).toString();
                }

                if (col < QtDataSource::COLUMN_COUNT && depth > 0)
                {
                    keywords += (model->data(index).toString());
                    if (col < QtDataSource::COL_BOOKING_TEXT)
                    {
                        keywords += '|';
                    }
                   if (col == QtDataSource::COL_BOOKING_TEXT)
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
    m_ptrTreeViewModel = new QStandardItemModel(categoriesCount, QtDataSource::COLUMN_COUNT);

    for (int categoryRow = 0; categoryRow < categoriesCount; ++categoryRow)
    {
        QModelIndex  index = m_ptrTreeViewModel->index(categoryRow, 0);
        QString categoryToInsert = categoryList->at(categoryRow);
        m_ptrTreeViewModel->setData(index, categoryToInsert);
        m_ptrTreeViewModel->insertRows(0, reader.GetRowsCountForCategory(categoryToInsert), index);
        m_ptrTreeViewModel->insertColumns(0, QtDataSource::COLUMN_COUNT, index);
        for (int row = 0; row < reader.GetRowsCountForCategory(categoryToInsert); ++row)
        {
            for (int col = 0; col < QtDataSource::COLUMN_COUNT; ++col)
            {
                QString keyword = reader.GetKeywordForCategory(row, col, categoryToInsert);
                m_ptrTreeViewModel->setData(m_ptrTreeViewModel->index(row, col, index), keyword);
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


