#include "QtAddEditCategory.h"

QtAddEditCategory::QtAddEditCategory(QWidget *parent, std::multimap<QString, QList<QString>>* categorizationPtr, QString pathToResultedCSVFile)
	: QWidget(parent)
	, m_BeneficiaryList{}
	, m_Reason4PaymentList{}
	, m_BookingTextList{}
	, m_BeneficiaryListModel{}
	, m_Reason4PaymentListModel{}
	, m_BookingTextListModel{}
	, m_BeneficiaryListModelSelection{ &m_BeneficiaryListModel }
	, m_Reason4PaymentListModelSelection{ &m_Reason4PaymentListModel }
	, m_BookingTextListModelSelection{ &m_BookingTextListModel }
	, m_CategorizationPtr{ categorizationPtr }
	, m_PathToResultedCSVFile{ pathToResultedCSVFile }
	, m_CurrentCategory{}
	, m_beforeEdit{}
	, m_isEditing{false}
{
	ui.setupUi(this);
	m_BeneficiaryListModel.setStringList(m_BeneficiaryList);
	m_Reason4PaymentListModel.setStringList(m_Reason4PaymentList);
	m_BookingTextListModel.setStringList(m_BookingTextList);
	ui.listView_Beneficiary->setModel(&m_BeneficiaryListModel);
	ui.listView_Reason4Payment->setModel(&m_Reason4PaymentListModel);
	ui.listView_BookingText->setModel(&m_BookingTextListModel);

	m_selectionModelBeneficiary = ui.listView_Beneficiary->selectionModel();
	m_selectionModelReason4Payment = ui.listView_Reason4Payment->selectionModel();
	m_selectionModelBookingText = ui.listView_BookingText->selectionModel();

	QObject::connect(m_selectionModelBeneficiary, SIGNAL(currentChanged(const QModelIndex&, const QModelIndex&)), this, SLOT(ReactOnCurrentBeneficiary(const QModelIndex&, const QModelIndex&)));
	QObject::connect(m_selectionModelReason4Payment, SIGNAL(currentChanged(const QModelIndex&, const QModelIndex&)), this, SLOT(ReactOnCurrentReason4Payment(const QModelIndex&, const QModelIndex&)));
	QObject::connect(m_selectionModelBookingText, SIGNAL(currentChanged(const QModelIndex&, const QModelIndex&)), this, SLOT(ReactOnCurrentBookingText(const QModelIndex&, const QModelIndex&)));

	QObject::connect(ui.listView_Beneficiary, SIGNAL(doubleClicked(const QModelIndex&)), this, SLOT(ReactOnActivatedBeneficiary(const QModelIndex&)));
	QObject::connect(ui.listView_Reason4Payment, SIGNAL(doubleClicked(const QModelIndex&)), this, SLOT(ReactOnActivatedReason4Payment(const QModelIndex&)));
	QObject::connect(ui.listView_BookingText, SIGNAL(doubleClicked(const QModelIndex&)), this, SLOT(ReactOnActivatedBookingText(const QModelIndex&)));
}

QtAddEditCategory::~QtAddEditCategory()
{
}

void QtAddEditCategory::SetCurrentCategory(QString currCategory)
{
	if (currCategory != m_CurrentCategory)
	{
		m_CurrentCategory = currCategory;
		ui.label_CurrCategory->setText(m_CurrentCategory);
		// TODO Find changed category and update
		m_BeneficiaryList.clear();
		m_Reason4PaymentList.clear();
		m_BookingTextList.clear();
		m_BeneficiaryListModel.stringList().clear();
		m_Reason4PaymentListModel.stringList().clear();
		m_BookingTextListModel.stringList().clear();
		std::pair<std::multimap<QString, QList<QString>>::iterator, std::multimap<QString, QList<QString>>::iterator> mmapDataModelCurrentCategory;
		mmapDataModelCurrentCategory = QtDataSource::GetDataModelCategorization()->equal_range(m_CurrentCategory);
		for (std::multimap<QString, QList<QString>>::iterator it = mmapDataModelCurrentCategory.first; it != mmapDataModelCurrentCategory.second; it++)
		{
			m_BeneficiaryList.append(it->second[0]);
			m_Reason4PaymentList.append(it->second[1]);
			m_BookingTextList.append(it->second[2]);

			//m_BeneficiaryListModel.stringList().append(it->second[0]);  // does not work: the entries are not visible
			//m_Reason4PaymentListModel.stringList().append(it->second[1]);
			//m_BookingTextListModel.stringList().append(it->second[2]);
		}
		m_BeneficiaryListModel.setStringList(m_BeneficiaryList);
		m_Reason4PaymentListModel.setStringList(m_Reason4PaymentList);
		m_BookingTextListModel.setStringList(m_BookingTextList);
	}	
}

void QtAddEditCategory::SetEditedData(QString before, QString after, QString categoryBefore, int row, int col)
{
	std::pair<std::multimap<QString, QList<QString>>::iterator, std::multimap<QString, QList<QString>>::iterator> mmapDataModelCurrentCategory;
	mmapDataModelCurrentCategory = QtDataSource::GetDataModelCategorization()->equal_range(categoryBefore);
	// update main model
	for (std::multimap<QString, QList<QString>>::iterator it = mmapDataModelCurrentCategory.first; it != mmapDataModelCurrentCategory.second; it++)
	{
		if (it->second[col] == before)
		{
			it->second[col] = after;
			break;
		}
	}

	// update items in AddEdit form
	int index = m_BeneficiaryList.indexOf(before);
	switch (col)
	{
	case 0:
		{ m_BeneficiaryList.replace(index, after); m_BeneficiaryListModel.setStringList(m_BeneficiaryList); }
		break;
	case 1:
		{ index = m_Reason4PaymentList.indexOf(before); m_Reason4PaymentList.replace(index, after); m_Reason4PaymentListModel.setStringList(m_Reason4PaymentList); }
		break;
	case 2:
		{ index = m_BookingTextList.indexOf(before); m_BookingTextList.replace(index, after); m_BookingTextListModel.setStringList(m_BookingTextList); }
	default:
		break;
	}
}

void QtAddEditCategory::ReactOnCurrentBeneficiary(const QModelIndex& curr, const QModelIndex& prev)
{
	QString current = ui.listView_Beneficiary->model()->data(prev).toString();
	if ((current != m_beforeEdit) && m_isEditing)
	{
		m_BeneficiaryList.removeAll(m_beforeEdit);
		if (!current.isNull() && !current.isEmpty())
		{
			m_BeneficiaryList.append(current);
		}			
		m_isEditing = false;
	}
}

void QtAddEditCategory::ReactOnCurrentReason4Payment(const QModelIndex& curr, const QModelIndex& prev)
{
	QString current = ui.listView_Reason4Payment->model()->data(prev).toString();
	if ((current != m_beforeEdit) && m_isEditing)
	{
		m_Reason4PaymentList.removeAll(m_beforeEdit);
		if (!current.isNull() && !current.isEmpty())
		{
			m_Reason4PaymentList.append(current);
		}			
		m_isEditing = false;
	}
}

void QtAddEditCategory::ReactOnCurrentBookingText(const QModelIndex& curr, const QModelIndex& prev)
{
	QString current = ui.listView_BookingText->model()->data(prev).toString();
	if ((current != m_beforeEdit) && m_isEditing)
	{
		m_BookingTextList.removeAll(m_beforeEdit);
		if (!current.isNull() && !current.isEmpty())
		{
			m_BookingTextList.append(current);
		}			
		m_isEditing = false;
	}
}

void QtAddEditCategory::ReactOnActivatedBeneficiary(const QModelIndex& in)
{
	m_beforeEdit = ui.listView_Beneficiary->model()->data(in).toString();
	m_isEditing = true;
}

void QtAddEditCategory::ReactOnActivatedReason4Payment(const QModelIndex& in )
{
	m_beforeEdit = ui.listView_Reason4Payment->model()->data(in).toString();
	m_isEditing = true;
}

void QtAddEditCategory::ReactOnActivatedBookingText(const QModelIndex& in )
{
	m_beforeEdit = ui.listView_BookingText->model()->data(in).toString();
	m_isEditing = true;
}

void QtAddEditCategory::on_pushButton_Beneficiary_pressed()
{
	QString newBeneficiary{ ui.lineEdit_Beneficiary->text() };
	if (!m_BeneficiaryList.contains(newBeneficiary))
	{
		m_BeneficiaryList.removeDuplicates();		
		m_BeneficiaryList.append(newBeneficiary);
		m_BeneficiaryList.removeAll("");
		m_BeneficiaryListModel.setStringList(m_BeneficiaryList);
	}
}

void QtAddEditCategory::on_pushButton_ReasonForPayment_pressed()
{
	QString newReason4Payment{ ui.lineEdit_ReasonForPayment->text() };
	if (!m_Reason4PaymentList.contains(newReason4Payment))
	{
		m_Reason4PaymentList.removeDuplicates(); // empty strings
		m_Reason4PaymentList.append(newReason4Payment);
		m_Reason4PaymentList.removeAll("");
		m_Reason4PaymentListModel.setStringList(m_Reason4PaymentList);
	}	
}

void QtAddEditCategory::on_pushButton_BookingText_pressed()
{
	QString newBookingText{ ui.lineEdit_BookingText->text() };
	if (!m_BookingTextList.contains(newBookingText))
	{
		m_BookingTextList.removeDuplicates();
		m_BookingTextList.append(newBookingText);
		m_BookingTextList.removeAll("");
		m_BookingTextListModel.setStringList(m_BookingTextList);
	}	
}

void QtAddEditCategory::on_pushButton_Save_pressed()
{
	// cleanup lists
	m_BeneficiaryList.removeAll("");
	m_Reason4PaymentList.removeAll("");
	m_BookingTextList.removeAll("");
	QStringList beneficiaries{ m_BeneficiaryListModel.stringList() };
	QStringList reasns4Payment{ m_Reason4PaymentListModel.stringList() };
	QStringList bookingTexts{ m_BookingTextListModel.stringList() };
	beneficiaries.removeAll("");
	reasns4Payment.removeAll("");
	bookingTexts.removeAll("");
	m_BeneficiaryListModel.setStringList(beneficiaries);
	m_Reason4PaymentListModel.setStringList(reasns4Payment);
	m_BookingTextListModel.setStringList(bookingTexts);
	
	// Introduce changes into categorization source
	int maxNumberOfKeywords{ FindMaxSizeOfHeaderLists() };
	uint numberOfBeneficiaryKeywords = m_BeneficiaryListModel.stringList().count();        // m_BeneficiaryList.count();
	uint numberOfReason4PaymentKeywords = m_Reason4PaymentListModel.stringList().count();  // m_Reason4PaymentList.count();
	uint numberOfBookingTextKeywords = m_BookingTextListModel.stringList().count();        // m_BookingTextList.count();
	
	m_CategorizationPtr->erase(m_CurrentCategory);
	for (int i = 0; i < maxNumberOfKeywords; i++)
	{
		QList<QString> keywords{ numberOfBeneficiaryKeywords > i ? m_BeneficiaryListModel.stringList()[i] : "", numberOfReason4PaymentKeywords > i ? m_Reason4PaymentListModel.stringList()[i] : "", numberOfBookingTextKeywords > i ? m_BookingTextListModel.stringList()[i] : "" };
		std::pair<QString, QList<QString>> item = std::make_pair(m_CurrentCategory, keywords);
		m_CategorizationPtr->emplace(item);
	}		
}

void QtAddEditCategory::on_pushButton_ExportCSV_pressed()
{
	/* QString path2{ "C://Users//Vladimir//source//repos//QtClassifcatorSSKA//x64//Debug//CategorizationUpdated.csv" };*/
	QtAddEditCategory::on_pushButton_Save_pressed();

	QFile file(QtDataSource::GetInstance()->GetPathToOutputCsvFile());
	if (!file.open(QIODevice::Append | QIODevice::Text))
	{
		exit(-1);
	}
	file.resize(0);
	QTextStream stream( &file );
	// get categorization strings
	stream << QtDataSource::s_CsvHeaders;
	for (std::multimap<QString, QList<QString>>::iterator itr = m_CategorizationPtr->begin(); itr != m_CategorizationPtr->end(); itr++)
	{
		QString csvRow{ itr->first + ';' };      // Category
		csvRow += itr->second[0] + ";";          // Beneficiary
		csvRow += itr->second[1] + ";";          // ReasonForPayment
		csvRow += itr->second[2] + ";" + "\n";   // BookingText
		stream << csvRow;
		stream.flush();
	}		
	file.close();
}

void QtAddEditCategory::on_pushButton_Close_pressed()
{
	ui.label_CurrCategory->setText("");
	ui.lineEdit_Category->setText("");
	ui.lineEdit_Beneficiary->setText("");
	ui.lineEdit_BookingText->setText("");
	ui.lineEdit_ReasonForPayment->setText("");
	this->close();
}

int QtAddEditCategory::FindMaxSizeOfHeaderLists()
{	
	return std::max({ m_BeneficiaryListModel.stringList().count(), m_Reason4PaymentListModel.stringList().count(), m_BookingTextListModel.stringList().count() });
}

void QtAddEditCategory::on_pushButton_SetCategory_pressed()
{
	m_CurrentCategory = ui.lineEdit_Category->text();
	ui.label_CurrCategory->setText(m_CurrentCategory);

	m_BeneficiaryList.clear();
	m_Reason4PaymentList.clear();
	m_BookingTextList.clear();
	m_BeneficiaryListModel.setStringList(m_BeneficiaryList);
	m_Reason4PaymentListModel.setStringList(m_Reason4PaymentList);
	m_BookingTextListModel.setStringList(m_BookingTextList);

}
