#include "QtClassifierSSKA.h"

#include "QtCsvFileReader.h"
#include "stdafx.h"
#include <QtWidgets/QApplication>


int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QtClassifierSSKA windowMain;
    windowMain.setWindowTitle("SSKA Categorizer");
    windowMain.setWindowIcon(QIcon(":/Categorizer/IconSSKAsmall.ico"));
    const QtCsvFileReader reader(&windowMain, QtDataSource::GetInstance()->GetPathToInputCsvFile());
    reader.FeedDataModels();   
    windowMain.InitializeTreeViewModel(reader);
        
    windowMain.show();
    return app.exec();
}
