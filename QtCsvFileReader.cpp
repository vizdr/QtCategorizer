#include "QtCsvFileReader.h"


QtCsvFileReader::QtCsvFileReader(QObject *parent, const QString& pathToCsvFile, QStandardItemModel* csvModel)
	: QObject(parent)
    , m_pathToCsvFile{ pathToCsvFile }
    , m_foundCategories{}
    , m_ptrDataModelCategorization{QtDataSource::GetDataModelCategorization() }
{
}

QtCsvFileReader::~QtCsvFileReader()
{
}

bool QtCsvFileReader::FeedDataModels()
{
     // Open the file from the resources. Instead of the file
     // Need to specify the path to your desired file
    QFile file(m_pathToCsvFile);
    if (!file.open(QFile::ReadOnly | QFile::Text))
    {
        qWarning() << "Failed to open CSV file:" << m_pathToCsvFile;
        return false;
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
            QList<QString> keywords{ "", "", "" };

            // consider that the line separated by semicolons into columns
            QList<QString> items = line.split(QtDataSource::CSV_DELIMITER);

            for (size_t i = 0; i < items.count(); i++)
            {
                if (i > 0 && i < (QtDataSource::COLUMN_COUNT + 1))
                {
                    keywords[i-1] =  items[i];
                }
            }

            newCategory = items.count() > 0 ? items[0] : "";            

            if (currentCategory != newCategory)
            {
                currentCategory = newCategory;
                m_foundCategories.append(newCategory);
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

    return true;
}


int QtCsvFileReader::GetRowsCountForCategory(const QString& category) const
{
    return m_ptrDataModelCategorization->count(category);
}

QList<QString>* QtCsvFileReader::GetCategoryList() const
{
    return const_cast<QList<QString>*>(&m_foundCategories);
}

QString QtCsvFileReader::GetKeywordForCategory(int rowNumber, int columnNumber, const QString& category) const
{
    std::pair<std::multimap<QString, QList<QString>>::iterator, std::multimap<QString, QList<QString>>::iterator> categoryRange;

    categoryRange = QtDataSource::GetDataModelCategorization()->equal_range(category);
    int currentRow{ 0 };
    QString resultString{};

    for (std::multimap<QString, QList<QString>>::iterator iterator = categoryRange.first; iterator != categoryRange.second; currentRow++)
    {
        if (currentRow == rowNumber)
        {
            resultString = iterator->second[columnNumber];
            break;
        }
        else
        {
            ++iterator;
        }
    }
    return resultString;
}

QString QtCsvFileReader::GetPathToCsvFile() const
{
    return m_pathToCsvFile;
}
