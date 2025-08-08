
#include "QtDataSource.h"

QtDataSource::QtDataSource(QObject *parent, QString pathToInputCsvFile, QString pathToOutputCsvFile)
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
	if (!s_Instance )
	{
		s_Instance = new QtDataSource(nullptr);
	}
	return s_Instance;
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
QtDataSource* QtDataSource::s_Instance = 0;