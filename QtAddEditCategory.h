#pragma once

#include <QWidget>
#include <QFile>
#include <QTextStream>
#include "ui_QtAddEditCategory.h"
#include <QtWidgets/QMainWindow>
#include <QStringListModel>
#include <QMessageBox>
#include <QDebug>

#include "QtDataSource.h"

class QtAddEditCategory : public QWidget
{
	Q_OBJECT

public:
	QtAddEditCategory(QWidget *parent = Q_NULLPTR, std::multimap<QString, QList<QString>>* categorizationPtr = QtDataSource::GetDataModelCategorization(), const QString& pathToResultedCSVFile = "");
	~QtAddEditCategory();

	void SetCurrentCategory(const QString& currCategory);
	void SetEditedData(const QString& before, const QString& after, const QString& categoryBefore, int row, int col);

public slots:
	void on_pushButton_ExportCSV_pressed();

	void ReactOnCurrentBeneficiary(const QModelIndex&, const QModelIndex&);
	void ReactOnCurrentReason4Payment(const QModelIndex&, const QModelIndex&);
	void ReactOnCurrentBookingText(const QModelIndex&, const QModelIndex&);

	void ReactOnActivatedBeneficiary(const QModelIndex&);
	void ReactOnActivatedReason4Payment(const QModelIndex&);
	void ReactOnActivatedBookingText(const QModelIndex&);

private slots:
	void on_pushButton_SetCategory_pressed();
	void on_pushButton_Beneficiary_pressed();
	void on_pushButton_ReasonForPayment_pressed();
	void on_pushButton_BookingText_pressed();
	void on_pushButton_Save_pressed();	
	void on_pushButton_Close_pressed();

private:
	Ui::QtAddEditCategory ui;
	QStringList m_BeneficiaryList;
	QStringList m_Reason4PaymentList;
	QStringList m_BookingTextList;
	QStringListModel m_BeneficiaryListModel;
	QStringListModel m_Reason4PaymentListModel;
	QStringListModel m_BookingTextListModel;
	QItemSelectionModel m_BeneficiaryListModelSelection;
	QItemSelectionModel m_Reason4PaymentListModelSelection;
	QItemSelectionModel m_BookingTextListModelSelection;
	std::multimap<QString, QList<QString>>* m_CategorizationPtr;
	QString m_PathToResultedCSVFile;
	QString m_CurrentCategory;
	QString m_beforeEdit;
	bool m_isEditing;

	QItemSelectionModel* m_selectionModelBeneficiary;
	QItemSelectionModel* m_selectionModelReason4Payment;
	QItemSelectionModel* m_selectionModelBookingText;

	int FindMaxSizeOfHeaderLists();
	void HandleListEdit(QListView* listView, QStringList& list, const QModelIndex& prev);
	void HandleListActivation(QListView* listView, const QModelIndex& index);

};
