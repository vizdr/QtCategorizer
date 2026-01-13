#include <QtTest>
#include <QStandardItemModel>
#include <QTemporaryFile>
#include <QTextStream>
#include "QtDataSource.h"
#include "QtCsvFileReader.h"




class QtTestCategorizer : public QObject
{
    Q_OBJECT

private slots:

    void initTestCase_data()
    {
        qDebug("Creates a global test data table.");
    }

    void initTestCase()
    {
        qDebug("Called before the first test function is executed.");
    }

    void init()
    {
        qDebug("Called before each test function is executed.");
    }

    void testDataSourceSingleton()
    {
        QtDataSource* ds1{ QtDataSource::GetInstance() };
        QtDataSource* ds2{ QtDataSource::GetInstance() };
        QVERIFY(ds1 != nullptr);
        QCOMPARE(ds1, ds2); // Verify singleton returns same instance
    }

    void testDataSourceHeaders()
    {
        QtDataSource* ds{ QtDataSource::GetInstance() };
        auto headers = ds->s_Headers;
        auto csv_headers = ds->s_CsvHeaders;
        QVERIFY(csv_headers.contains("Booking"));
        QCOMPARE(headers.count(), 3);
        QCOMPARE(headers[0], QString("Beneficiary"));
        QCOMPARE(headers[1], QString("Reason for payment"));
        QCOMPARE(headers[2], QString("Booking text"));
    }

    void testColumnConstants()
    {
        QCOMPARE(QtDataSource::COLUMN_COUNT, 3);
        QCOMPARE(QtDataSource::COL_BENEFICIARY, 0);
        QCOMPARE(QtDataSource::COL_REASON_FOR_PAYMENT, 1);
        QCOMPARE(QtDataSource::COL_BOOKING_TEXT, 2);
    }

    void testCsvFileReaderWithValidFile()
    {
        // Create a temporary CSV file for testing
        QTemporaryFile tempFile;
        QVERIFY(tempFile.open());

        QTextStream stream(&tempFile);
        stream << "Category;Beneficiary;Reason for payment;Booking text\n";
        stream << "TestCategory;TestBeneficiary;TestReason;TestBooking\n";
        stream << "TestCategory;AnotherBeneficiary;AnotherReason;AnotherBooking\n";
        stream.flush();

        QString filePath = tempFile.fileName();
        tempFile.close();

        // Test reading the CSV file
        QtCsvFileReader reader(nullptr, filePath);
        QVERIFY(reader.FeedDataModels());

        // Verify category list
        QList<QString>* categories = reader.GetCategoryList();
        QVERIFY(categories != nullptr);
        QCOMPARE(categories->count(), 1);
        QCOMPARE(categories->at(0), QString("TestCategory"));

        // Verify row count for category
        QCOMPARE(reader.GetRowsCountForCategory("TestCategory"), 2);

        // Verify keywords
        QString keyword = reader.GetKeywordForCategory(0, QtDataSource::COL_BENEFICIARY, "TestCategory");
        QCOMPARE(keyword, QString("TestBeneficiary"));
    }

    void testCsvFileReaderWithInvalidFile()
    {
        // Test with non-existent file
        QtCsvFileReader reader(nullptr, "nonexistent_file.csv");
        QVERIFY(!reader.FeedDataModels());
    }

    void testCsvFileReaderEmptyFile()
    {
        QTemporaryFile tempFile;
        QVERIFY(tempFile.open());
        QString filePath = tempFile.fileName();
        tempFile.close();

        QtCsvFileReader reader(nullptr, filePath);
        QVERIFY(reader.FeedDataModels());

        QList<QString>* categories = reader.GetCategoryList();
        QCOMPARE(categories->count(), 0);
    }

    void testCsvFileReaderGetKeywordEdgeCases()
    {
        QTemporaryFile tempFile;
        QVERIFY(tempFile.open());

        QTextStream stream(&tempFile);
        stream << "Category;Beneficiary;Reason for payment;Booking text\n";
        stream << "EdgeCase;;;EmptyFields\n";
        stream.flush();

        QString filePath = tempFile.fileName();
        tempFile.close();

        QtCsvFileReader reader(nullptr, filePath);
        QVERIFY(reader.FeedDataModels());

        // Test getting keywords from row with empty fields
        QString keyword = reader.GetKeywordForCategory(0, QtDataSource::COL_BENEFICIARY, "EdgeCase");
        QCOMPARE(keyword, QString(""));

        keyword = reader.GetKeywordForCategory(0, QtDataSource::COL_BOOKING_TEXT, "EdgeCase");
        QCOMPARE(keyword, QString("EmptyFields"));
    }

    void testCsvFileReaderMultipleCategories()
    {
        QTemporaryFile tempFile;
        QVERIFY(tempFile.open());

        QTextStream stream(&tempFile);
        stream << "Category;Beneficiary;Reason for payment;Booking text\n";
        stream << "Category1;Ben1;Reason1;Book1\n";
        stream << "Category2;Ben2;Reason2;Book2\n";
        stream << "Category1;Ben3;Reason3;Book3\n";
        stream.flush();

        QString filePath = tempFile.fileName();
        tempFile.close();

        QtCsvFileReader reader(nullptr, filePath);
        QVERIFY(reader.FeedDataModels());

        QList<QString>* categories = reader.GetCategoryList();
        QCOMPARE(categories->count(), 2);
        QVERIFY(categories->contains("Category1"));
        QVERIFY(categories->contains("Category2"));

        QCOMPARE(reader.GetRowsCountForCategory("Category1"), 2);
        QCOMPARE(reader.GetRowsCountForCategory("Category2"), 1);
    }

    void testGetKeywordInvalidRowNumber()
    {
        QTemporaryFile tempFile;
        QVERIFY(tempFile.open());

        QTextStream stream(&tempFile);
        stream << "Category;Beneficiary;Reason for payment;Booking text\n";
        stream << "TestCat;Ben1;Reason1;Book1\n";
        stream.flush();

        QString filePath = tempFile.fileName();
        tempFile.close();

        QtCsvFileReader reader(nullptr, filePath);
        QVERIFY(reader.FeedDataModels());

        // Test with invalid row number (out of range)
        QString keyword = reader.GetKeywordForCategory(999, QtDataSource::COL_BENEFICIARY, "TestCat");
        QCOMPARE(keyword, QString(""));
    }

    void cleanup()
    {
        qDebug("Called after every test function.");
    }

    void cleanupTestCase()
    {
        qDebug("Called after the last test function was executed.");
    }
};

QTEST_MAIN(QtTestCategorizer)
#include "tst_categorizer.moc"
