#pragma once

#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QStandardItemModel>
#include <QList>
#include <QString>
#include "QtDataSource.h"


class QtCsvFileReader : public QObject
{
	Q_OBJECT

public:
	QtCsvFileReader(QObject *parent, const QString& pathToCsvFile, QStandardItemModel* csvModel = nullptr );
	~QtCsvFileReader();

	bool FeedDataModels();
	int GetRowsCountForCategory(const QString& category) const;
	QList<QString>* GetCategoryList() const;
	QString GetKeywordForCategory(int rowNumber, int columnNumber, const QString& category) const;
	QString GetPathToCsvFile() const;

private:
	QString m_pathToCsvFile;
	QList<QString> m_foundCategories;
	std::multimap<QString, QList<QString>>* m_ptrDataModelCategorization;
};