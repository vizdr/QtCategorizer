#include "QtClassifierSSKA.h"

#include "QtCsvFileReader.h"
#include "stdafx.h"
#include <QtWidgets/QApplication>
#include <QMessageBox>


int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QtClassifierSSKA windowMain;
    windowMain.setWindowTitle("SSKA Categorizer");
    windowMain.setWindowIcon(QIcon(":/Categorizer/IconSSKAsmall.ico"));

    QtCsvFileReader reader(&windowMain, QtDataSource::GetInstance()->GetPathToInputCsvFile());
    if (!reader.FeedDataModels())
    {
        QMessageBox::critical(nullptr, "Startup Error",
            QString("Failed to load categorization data from:\n%1\n\nPlease ensure the file exists and is readable.")
                .arg(QtDataSource::GetInstance()->GetPathToInputCsvFile()));
        return 1;
    }

    windowMain.InitializeTreeViewModel(reader);
    windowMain.show();
    return app.exec();
}
