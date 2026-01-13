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

	// Column constants
	static constexpr int COLUMN_COUNT = 3;
	static constexpr int COL_BENEFICIARY = 0;
	static constexpr int COL_REASON_FOR_PAYMENT = 1;
	static constexpr int COL_BOOKING_TEXT = 2;

	// Default file name constants
	static constexpr const char* DEFAULT_INPUT_FILENAME = "Categorization.csv";
	static constexpr const char* DEFAULT_OUTPUT_FILENAME = "CategorizationUpdated.csv";

	// CSV format constants
	static constexpr const char* CSV_DELIMITER = ";";

private:

	QtDataSource(QObject* parent, const QString& pathToInputCsvFile = QApplication::applicationDirPath() + "/" + DEFAULT_INPUT_FILENAME, const QString& pathToOutputCsvFile = QApplication::applicationDirPath() + "/" + DEFAULT_OUTPUT_FILENAME);
	QString m_pathToInputCsvFile;
	QString m_pathToOutputCsvFile;
	static std::multimap<QString, QList<QString>> s_Categorization;

};
