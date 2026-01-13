#include "QtAddEditCategory.h"

QtAddEditCategory::QtAddEditCategory(QWidget *parent, std::multimap<QString, QList<QString>>* categorizationPtr, const QString& pathToResultedCSVFile)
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

	connect(m_selectionModelBeneficiary, &QItemSelectionModel::currentChanged,
	        this, &QtAddEditCategory::ReactOnCurrentBeneficiary);
	connect(m_selectionModelReason4Payment, &QItemSelectionModel::currentChanged,
	        this, &QtAddEditCategory::ReactOnCurrentReason4Payment);
	connect(m_selectionModelBookingText, &QItemSelectionModel::currentChanged,
	        this, &QtAddEditCategory::ReactOnCurrentBookingText);

	connect(ui.listView_Beneficiary, &QListView::doubleClicked,
	        this, &QtAddEditCategory::ReactOnActivatedBeneficiary);
	connect(ui.listView_Reason4Payment, &QListView::doubleClicked,
	        this, &QtAddEditCategory::ReactOnActivatedReason4Payment);
	connect(ui.listView_BookingText, &QListView::doubleClicked,
	        this, &QtAddEditCategory::ReactOnActivatedBookingText);
}

QtAddEditCategory::~QtAddEditCategory()
{
}

void QtAddEditCategory::SetCurrentCategory(const QString& currCategory)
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
		for (std::multimap<QString, QList<QString>>::iterator iterator = mmapDataModelCurrentCategory.first; iterator != mmapDataModelCurrentCategory.second; iterator++)
		{
			m_BeneficiaryList.append(iterator->second[0]);
			m_Reason4PaymentList.append(iterator->second[1]);
			m_BookingTextList.append(iterator->second[2]);
		}
		m_BeneficiaryListModel.setStringList(m_BeneficiaryList);
		m_Reason4PaymentListModel.setStringList(m_Reason4PaymentList);
		m_BookingTextListModel.setStringList(m_BookingTextList);
	}	
}

void QtAddEditCategory::SetEditedData(const QString& before, const QString& after, const QString& categoryBefore, int row, int col)
{
	std::pair<std::multimap<QString, QList<QString>>::iterator, std::multimap<QString, QList<QString>>::iterator> mmapDataModelCurrentCategory;
	mmapDataModelCurrentCategory = QtDataSource::GetDataModelCategorization()->equal_range(categoryBefore);
	// update main model
	for (std::multimap<QString, QList<QString>>::iterator iterator = mmapDataModelCurrentCategory.first; iterator != mmapDataModelCurrentCategory.second; iterator++)
	{
		if (iterator->second[col] == before)
		{
			iterator->second[col] = after;
			break;
		}
	}

	// update items in AddEdit form
	int index = -1;
	switch (col)
	{
	case QtDataSource::COL_BENEFICIARY:
		index = m_BeneficiaryList.indexOf(before);
		if (index >= 0)
		{
			m_BeneficiaryList.replace(index, after);
			m_BeneficiaryListModel.setStringList(m_BeneficiaryList);
		}
		break;
	case QtDataSource::COL_REASON_FOR_PAYMENT:
		index = m_Reason4PaymentList.indexOf(before);
		if (index >= 0)
		{
			m_Reason4PaymentList.replace(index, after);
			m_Reason4PaymentListModel.setStringList(m_Reason4PaymentList);
		}
		break;
	case QtDataSource::COL_BOOKING_TEXT:
		index = m_BookingTextList.indexOf(before);
		if (index >= 0)
		{
			m_BookingTextList.replace(index, after);
			m_BookingTextListModel.setStringList(m_BookingTextList);
		}
		break;
	default:
		break;
	}
}

// Helper method to handle list editing (reduces code duplication)
void QtAddEditCategory::HandleListEdit(QListView* listView, QStringList& list, const QModelIndex& previous)
{
	QString current = listView->model()->data(previous).toString();
	if ((current != m_beforeEdit) && m_isEditing)
	{
		list.removeAll(m_beforeEdit);
		if (!current.isNull() && !current.isEmpty())
		{
			list.append(current);
		}
		m_isEditing = false;
	}
}

// Helper method to handle list activation (reduces code duplication)
void QtAddEditCategory::HandleListActivation(QListView* listView, const QModelIndex& index)
{
	m_beforeEdit = listView->model()->data(index).toString();
	m_isEditing = true;
}

void QtAddEditCategory::ReactOnCurrentBeneficiary(const QModelIndex& current, const QModelIndex& previous)
{
	HandleListEdit(ui.listView_Beneficiary, m_BeneficiaryList, previous);
}

void QtAddEditCategory::ReactOnCurrentReason4Payment(const QModelIndex& current, const QModelIndex& previous)
{
	HandleListEdit(ui.listView_Reason4Payment, m_Reason4PaymentList, previous);
}

void QtAddEditCategory::ReactOnCurrentBookingText(const QModelIndex& current, const QModelIndex& previous)
{
	HandleListEdit(ui.listView_BookingText, m_BookingTextList, previous);
}

void QtAddEditCategory::ReactOnActivatedBeneficiary(const QModelIndex& index)
{
	HandleListActivation(ui.listView_Beneficiary, index);
}

void QtAddEditCategory::ReactOnActivatedReason4Payment(const QModelIndex& index)
{
	HandleListActivation(ui.listView_Reason4Payment, index);
}

void QtAddEditCategory::ReactOnActivatedBookingText(const QModelIndex& index)
{
	HandleListActivation(ui.listView_BookingText, index);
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
	QStringList reasonsForPayment{ m_Reason4PaymentListModel.stringList() };
	QStringList bookingTexts{ m_BookingTextListModel.stringList() };
	beneficiaries.removeAll("");
	reasonsForPayment.removeAll("");
	bookingTexts.removeAll("");
	m_BeneficiaryListModel.setStringList(beneficiaries);
	m_Reason4PaymentListModel.setStringList(reasonsForPayment);
	m_BookingTextListModel.setStringList(bookingTexts);
	
	// Introduce changes into categorization source
	int maxNumberOfKeywords{ FindMaxSizeOfHeaderLists() };
	uint numberOfBeneficiaryKeywords = m_BeneficiaryListModel.stringList().count();
	uint numberOfReason4PaymentKeywords = m_Reason4PaymentListModel.stringList().count();
	uint numberOfBookingTextKeywords = m_BookingTextListModel.stringList().count();
	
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
	QtAddEditCategory::on_pushButton_Save_pressed();

	QFile file(QtDataSource::GetInstance()->GetPathToOutputCsvFile());
	if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
	{
		qWarning() << "Failed to open file for writing:" << QtDataSource::GetInstance()->GetPathToOutputCsvFile();
		QMessageBox::critical(this, "Export Failed",
			QString("Could not open file for writing:\n%1").arg(QtDataSource::GetInstance()->GetPathToOutputCsvFile()));
		return;
	}
	QTextStream stream( &file );
	// get categorization strings
	stream << QtDataSource::s_CsvHeaders;
	for (std::multimap<QString, QList<QString>>::iterator categoryIterator = m_CategorizationPtr->begin(); categoryIterator != m_CategorizationPtr->end(); categoryIterator++)
	{
		QString csvRow{ categoryIterator->first + QtDataSource::CSV_DELIMITER };      // Category
		csvRow += categoryIterator->second[0] + QtDataSource::CSV_DELIMITER;          // Beneficiary
		csvRow += categoryIterator->second[1] + QtDataSource::CSV_DELIMITER;          // ReasonForPayment
		csvRow += categoryIterator->second[2] + QtDataSource::CSV_DELIMITER + "\n";   // BookingText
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
