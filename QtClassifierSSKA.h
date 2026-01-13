#pragma once

#include <QtWidgets/QMainWindow>
#include <QStandardItem>
#include "ui_QtClassifierSSKA.h"

#include "QtAddEditCategory.h"
#include "KeyEnterReceiver.h"
#include "QtCsvFileReader.h"

class QtClassifierSSKA : public QMainWindow
{
    Q_OBJECT

public:
    KeyEnterReceiver* m_key;
    QtClassifierSSKA(QWidget *parent = Q_NULLPTR);
    ~QtClassifierSSKA();
    void InitializeTreeViewModel(const QtCsvFileReader& reader);
    // tree model viewer for debug 
    void traverseModel(const QAbstractItemModel* model, const QModelIndex& parent = QModelIndex(), int depth = 0);

signals:
    void notifyEnter();

public slots:
    void ReactOnCurrent(const QModelIndex& current, const QModelIndex& previous);
    void ReactOnActivated(const QModelIndex& index);
    void OnEnterPressed();
    void OnDataChanged(const QModelIndex& start, const QModelIndex& end);   

private slots:
    void on_pushButton_AddNewCategory_pressed();
    void on_pushButton_SaveEdited_pressed();
    

private:
    Ui::QtClassifcatorSSKAClass ui;
    QtAddEditCategory m_addEditForm;
    QString m_itemBeforeEdit;
    QString m_itemAfterEdit;
    QLabel* statusBarLabel;
    bool m_isEditing;
    QStandardItemModel* m_ptrTreeViewModel;
    QItemSelectionModel* m_ptrSelectionModel;

    void SetTreeView1Model(QStandardItemModel* model);
    void SetSlots();
};
