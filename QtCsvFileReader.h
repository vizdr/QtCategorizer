#pragma once

#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QStandardItemModel>

#include "QtDataSource.h"


class QtCsvFileReader : public QObject
{
	Q_OBJECT

public:
	QtCsvFileReader(QObject *parent,  QString pathToCsvFile, QStandardItemModel* csvModel = nullptr );
	~QtCsvFileReader();

	void FeedDataModels() const;
	int GetRowsCountForCategory(QString category) const;
	QList<QString>* GetCategoryList() const;
	QString GetKeywordForCategory(int nrRow, int nrColumn, QString category) const;
	QString GetPathToCsvFile() const;

private:
	QString m_pathToCsvFile;
	QList<QString>* m_foundCategories;
	std::multimap<QString, QList<QString>>* m_ptrDataModelCategorization;
};