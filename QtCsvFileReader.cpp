#include "QtCsvFileReader.h"


QtCsvFileReader::QtCsvFileReader(QObject *parent, QString pathToCsvFile, QStandardItemModel* csvModel)
	: QObject(parent)   
    , m_pathToCsvFile{ pathToCsvFile }
    , m_foundCategories{ new QList<QString>() }
    , m_ptrDataModelCategorization{QtDataSource::GetDataModelCategorization() }
{ 
}

QtCsvFileReader::~QtCsvFileReader()
{
}

void QtCsvFileReader::FeedDataModels() const
{   
     // Open the file from the resources. Instead of the file
     // Need to specify the path to your desired file
    QFile file(m_pathToCsvFile);
    if (!file.open(QFile::ReadOnly | QFile::Text)) 
    {
        qDebug() << "File not found:" << m_pathToCsvFile;
    }
    else
    {
        // Create a thread to retrieve data from a file
        QTextStream in(&file);
        int rowNumber{ 0 };

        QString currentCategory = "Category";
        QString newCategory = "Category";
        //Reads the data up to the end of file
        while (!in.atEnd())
        {
            QString line = in.readLine();
            QList<QString> keywords{"", "", ""};
            // Adding to the model in line with the elements
            QList<QStandardItem*> standardItemsList;
            
            // consider that the line separated by semicolons into columns
            QList<QString> items = line.split(";");

            for (QString item : items)
            {
                standardItemsList.append(new QStandardItem(item));
            }

            for (size_t i = 0; i < items.count(); i++)
            {
                if (i > 0 && i < 4)
                {
                    keywords[i-1] =  items[i];
                }                
            }
            
            newCategory = standardItemsList[0]->text();            

            if (currentCategory != newCategory)
            {
                currentCategory = newCategory;
                m_foundCategories->append(newCategory);
            }
           
            if (rowNumber > 0)
            {                
                std::pair<QString, QList<QString>> item = std::make_pair(newCategory, keywords);
                m_ptrDataModelCategorization->emplace(item);
            }
            rowNumber++;            
        }
        file.close();
    }

}


int QtCsvFileReader::GetRowsCountForCategory(QString category) const
{
    return m_ptrDataModelCategorization->count(category);
}

QList<QString>* QtCsvFileReader::GetCategoryList() const
{
    return m_foundCategories;
}

QString QtCsvFileReader::GetKeywordForCategory(int nrRow, int nrColumn,  QString category) const
{
    std::pair<std::multimap<QString, QList<QString>>::iterator, std::multimap<QString, QList<QString>>::iterator> ret;

    ret = QtDataSource::GetDataModelCategorization()->equal_range(category);
    int row{ 0 };
    QString resString{};

    for (std::multimap<QString, QList<QString>>::iterator it = ret.first; it != ret.second; row++)
    {
        if (row == nrRow)
        {
            resString = it->second[nrColumn];
            break;
        }
        else
        {
            ++it;            
        }               
    }
    return resString;
}

QString QtCsvFileReader::GetPathToCsvFile() const
{
    return m_pathToCsvFile;
}
