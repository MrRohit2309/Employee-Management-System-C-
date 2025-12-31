/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *mainLayout;
    QGroupBox *groupActions;
    QGridLayout *gridLayoutButtons;
    QPushButton *btnAddEmployee;
    QPushButton *btnAddDeveloper;
    QPushButton *btnAddManager;
    QPushButton *btnViewAll;
    QPushButton *btnClear;
    QPushButton *btnSearch;
    QPushButton *btnUpdate;
    QPushButton *btnDelete;
    QPushButton *btnChangePost;
    QPushButton *btnSave;
    QTableWidget *tableWidget;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1147, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        mainLayout = new QVBoxLayout(centralwidget);
        mainLayout->setSpacing(10);
        mainLayout->setContentsMargins(10, 10, 10, 10);
        mainLayout->setObjectName("mainLayout");
        groupActions = new QGroupBox(centralwidget);
        groupActions->setObjectName("groupActions");
        gridLayoutButtons = new QGridLayout(groupActions);
        gridLayoutButtons->setObjectName("gridLayoutButtons");
        btnAddEmployee = new QPushButton(groupActions);
        btnAddEmployee->setObjectName("btnAddEmployee");

        gridLayoutButtons->addWidget(btnAddEmployee, 0, 0, 1, 1);

        btnAddDeveloper = new QPushButton(groupActions);
        btnAddDeveloper->setObjectName("btnAddDeveloper");

        gridLayoutButtons->addWidget(btnAddDeveloper, 0, 1, 1, 1);

        btnAddManager = new QPushButton(groupActions);
        btnAddManager->setObjectName("btnAddManager");

        gridLayoutButtons->addWidget(btnAddManager, 0, 2, 1, 1);

        btnViewAll = new QPushButton(groupActions);
        btnViewAll->setObjectName("btnViewAll");

        gridLayoutButtons->addWidget(btnViewAll, 0, 3, 1, 1);

        btnClear = new QPushButton(groupActions);
        btnClear->setObjectName("btnClear");

        gridLayoutButtons->addWidget(btnClear, 0, 4, 1, 1);

        btnSearch = new QPushButton(groupActions);
        btnSearch->setObjectName("btnSearch");

        gridLayoutButtons->addWidget(btnSearch, 1, 0, 1, 1);

        btnUpdate = new QPushButton(groupActions);
        btnUpdate->setObjectName("btnUpdate");

        gridLayoutButtons->addWidget(btnUpdate, 1, 1, 1, 1);

        btnDelete = new QPushButton(groupActions);
        btnDelete->setObjectName("btnDelete");

        gridLayoutButtons->addWidget(btnDelete, 1, 2, 1, 1);

        btnChangePost = new QPushButton(groupActions);
        btnChangePost->setObjectName("btnChangePost");

        gridLayoutButtons->addWidget(btnChangePost, 1, 3, 1, 1);

        btnSave = new QPushButton(groupActions);
        btnSave->setObjectName("btnSave");

        gridLayoutButtons->addWidget(btnSave, 1, 4, 1, 1);


        mainLayout->addWidget(groupActions);

        tableWidget = new QTableWidget(centralwidget);
        if (tableWidget->columnCount() < 4)
            tableWidget->setColumnCount(4);
        tableWidget->setObjectName("tableWidget");
        tableWidget->setAlternatingRowColors(true);
        tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
        tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableWidget->setShowGrid(true);
        tableWidget->setGridStyle(Qt::SolidLine);
        tableWidget->setRowCount(0);
        tableWidget->setColumnCount(4);

        mainLayout->addWidget(tableWidget);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Employee Management System", nullptr));
        groupActions->setTitle(QCoreApplication::translate("MainWindow", "Actions", nullptr));
        btnAddEmployee->setText(QCoreApplication::translate("MainWindow", "Add Employee", nullptr));
        btnAddDeveloper->setText(QCoreApplication::translate("MainWindow", "Add Developer", nullptr));
        btnAddManager->setText(QCoreApplication::translate("MainWindow", "Add Manager", nullptr));
        btnViewAll->setText(QCoreApplication::translate("MainWindow", "View All", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWindow", "Clear", nullptr));
        btnSearch->setText(QCoreApplication::translate("MainWindow", "Search", nullptr));
        btnUpdate->setText(QCoreApplication::translate("MainWindow", "Update", nullptr));
        btnDelete->setText(QCoreApplication::translate("MainWindow", "Delete", nullptr));
        btnChangePost->setText(QCoreApplication::translate("MainWindow", "Change Post", nullptr));
        btnSave->setText(QCoreApplication::translate("MainWindow", "Save CSV", nullptr));
        tableWidget->setHorizontalHeaderLabels(QStringList{
            QCoreApplication::translate("MainWindow", "ID", nullptr),
            QCoreApplication::translate("MainWindow", "Name", nullptr),
            QCoreApplication::translate("MainWindow", "Post", nullptr),
            QCoreApplication::translate("MainWindow", "Salary", nullptr)});
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
