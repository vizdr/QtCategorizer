
#include "QtDataSource.h"

QtDataSource::QtDataSource(QObject *parent, const QString& pathToInputCsvFile, const QString& pathToOutputCsvFile)
	: QObject(parent)
	, m_pathToInputCsvFile{ pathToInputCsvFile }
	, m_pathToOutputCsvFile{ pathToOutputCsvFile }
{

}

QtDataSource::~QtDataSource()
{
}

QtDataSource* QtDataSource::GetInstance()
{
	static QtDataSource instance(nullptr);
	return &instance;
}

std::multimap<QString, QList<QString>>* QtDataSource::GetDataModelCategorization()
{
	return &s_Categorization;
}

QString QtDataSource::GetPathToInputCsvFile() const
{
	return  m_pathToInputCsvFile;
}

QString QtDataSource::GetPathToOutputCsvFile() const
{
	return m_pathToOutputCsvFile;
}


std::multimap<QString, QList<QString>> QtDataSource::s_Categorization{ std::multimap<QString, QList<QString>>() };
QStringList QtDataSource::s_Headers{ QStringList() << "Category/Beneficiary" << "PurposeOfPayment" << "BookingText" };
QString QtDataSource::s_CsvHeaders{  "Category;Beneficiary;Reason4Payment;BookingText;\n" };