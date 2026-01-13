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

	QtDataSource(QObject* parent, const QString& pathToInputCsvFile = QApplication::applicationDirPath() + "/Categorization.csv", const QString& pathToOutputCsvFile = QApplication::applicationDirPath() + "/CategorizationUpdated.csv");
	QString m_pathToInputCsvFile;
	QString m_pathToOutputCsvFile;
	static std::multimap<QString, QList<QString>> s_Categorization;

};
