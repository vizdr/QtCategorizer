#include <QtTest>
#include <QStandardItemModel>
#include "QtDataSource.h"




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

    void myTest()
    {
        QtDataSource* ds{ QtDataSource::GetInstance() };
        auto headers = ds->s_Headers;
        auto csv_headers = ds->s_CsvHeaders;
        QVERIFY(csv_headers.contains("Booking")); // check that a condition is satisfied
        QCOMPARE(headers.count(), 3); // compare two values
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
