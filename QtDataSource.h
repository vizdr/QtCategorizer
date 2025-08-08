#pragma once

#include <QObject>
#include <QtWidgets/QApplication>
#include <QStandardItemModel>

class QtDataSource : public QObject
{
	Q_OBJECT

public:
	
	~QtDataSource();

	static QtDataSource* GetInstance();
	static std::multimap<QString, QList<QString>>* GetDataModelCategorization();
	
	QString GetPathToInputCsvFile() const;
	QString GetPathToOutputCsvFile() const;

	static QStringList s_Headers;
	static QString s_CsvHeaders;

private:

	QtDataSource(QObject* parent, QString m_pathToInputCsvFile = QApplication::applicationDirPath() + "/Categorization.csv", QString pathToOutputCsvFile = QApplication::applicationDirPath() + "/CategorizationUpdated.csv");
	static QtDataSource* s_Instance;
	QString m_pathToInputCsvFile;
	QString m_pathToOutputCsvFile;
	static std::multimap<QString, QList<QString>> s_Categorization;
	
};
