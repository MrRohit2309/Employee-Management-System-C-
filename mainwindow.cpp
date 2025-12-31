#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QInputDialog>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QLineEdit>
#include <QHeaderView>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Load data from 3 separate files
    manager.loadFromFiles();

    // Setup table columns
    ui->tableWidget->setColumnCount(4);
    QStringList headers = {"ID","Name","Post","Salary"};
    ui->tableWidget->setHorizontalHeaderLabels(headers);

    // BEST AUTO-FIT TABLE SETTINGS
    QHeaderView *header = ui->tableWidget->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    header->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(3, QHeaderView::ResizeToContents);

    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setAlternatingRowColors(true);
    ui->tableWidget->verticalHeader()->setDefaultSectionSize(28);

    // ❌ Removed auto-loading (table must be empty at startup)
    // refreshTable();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::refreshTable() {
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(manager.employees.size());

    for (int r = 0; r < manager.employees.size(); ++r) {
        auto e = manager.employees[r];

        ui->tableWidget->setItem(r, 0, new QTableWidgetItem(QString::number(e->getId())));
        ui->tableWidget->setItem(r, 1, new QTableWidgetItem(e->getName()));
        ui->tableWidget->setItem(r, 2, new QTableWidgetItem(e->getPost()));
        ui->tableWidget->setItem(r, 3, new QTableWidgetItem(QString::number(e->getSalary(), 'f', 2)));
    }
}

bool MainWindow::idExists(int id) const {
    return manager.findById(id) != nullptr;
}

//
// ----------------------- ADD EMPLOYEE -----------------------
//
void MainWindow::on_btnAddEmployee_clicked() {
    bool okId=false, okSalary=false;

    int id = QInputDialog::getInt(this, "Add Employee", "ID:", 0, 0, 1000000, 1, &okId);
    if (!okId) return;

    if (idExists(id)) {
        QMessageBox::warning(this,"Error","ID already exists");
        return;
    }

    QString name = QInputDialog::getText(this, "Add Employee", "Name:");
    double salary = QInputDialog::getDouble(this, "Add Employee", "Salary:", 0, 0, 1e9, 2, &okSalary);
    if (!okSalary) return;

    manager.employees.append(std::make_shared<Employee>(id, name, "Employee", salary));
    refreshTable();
}

//
// ----------------------- ADD DEVELOPER -----------------------
//
void MainWindow::on_btnAddDeveloper_clicked() {
    bool okId=false, okSalary=false;

    int id = QInputDialog::getInt(this, "Add Developer", "ID:", 0, 0, 1000000, 1, &okId);
    if (!okId) return;

    if (idExists(id)) {
        QMessageBox::warning(this,"Error","ID already exists");
        return;
    }

    QString name = QInputDialog::getText(this, "Add Developer", "Name:");
    double salary = QInputDialog::getDouble(this, "Add Developer", "Salary:", 0, 0, 1e9, 2, &okSalary);
    if (!okSalary) return;

    manager.employees.append(std::make_shared<Developer>(id, name, salary));
    refreshTable();
}

//
// ----------------------- ADD MANAGER -----------------------
//
void MainWindow::on_btnAddManager_clicked() {
    bool okId=false, okSalary=false;

    int id = QInputDialog::getInt(this, "Add Manager", "ID:", 0, 0, 1000000, 1, &okId);
    if (!okId) return;

    if (idExists(id)) {
        QMessageBox::warning(this,"Error","ID already exists");
        return;
    }

    QString name = QInputDialog::getText(this, "Add Manager", "Name:");
    double salary = QInputDialog::getDouble(this, "Add Manager", "Salary:", 0, 0, 1e9, 2, &okSalary);
    if (!okSalary) return;

    manager.employees.append(std::make_shared<Manager>(id, name, salary));
    refreshTable();
}

//
// ----------------------- VIEW ALL -----------------------
//
void MainWindow::on_btnViewAll_clicked() {
    refreshTable();
}

//
// ----------------------- CLEAR TABLE -----------------------
//
void MainWindow::on_btnClear_clicked() {
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
}

//
// ----------------------- SEARCH -----------------------
//
void MainWindow::on_btnSearch_clicked() {
    bool ok;
    int id = QInputDialog::getInt(this, "Search", "Enter ID:", 0, 0, 1000000, 1, &ok);
    if (!ok) return;

    auto e = manager.findById(id);
    if (!e) {
        QMessageBox::information(this, "Search", "Employee not found");
        return;
    }

    QString info = QString("ID: %1\nName: %2\nPost: %3\nSalary: %4")
                       .arg(e->getId())
                       .arg(e->getName())
                       .arg(e->getPost())
                       .arg(QString::number(e->getSalary(),'f',2));

    QMessageBox::information(this, "Employee Found", info);
}

//
// ----------------------- UPDATE -----------------------
//
void MainWindow::on_btnUpdate_clicked() {
    bool ok;
    int id = QInputDialog::getInt(this, "Update", "Enter ID to update:", 0, 0, 1000000, 1, &ok);
    if (!ok) return;

    auto e = manager.findById(id);
    if (!e) {
        QMessageBox::information(this, "Update", "Employee not found");
        return;
    }

    QString name = QInputDialog::getText(this, "Update", "New Name:", QLineEdit::Normal, e->getName());
    double salary = QInputDialog::getDouble(this, "Update", "New Salary:", e->getSalary(), 0, 1e9, 2, &ok);
    if (!ok) return;

    e->setName(name);
    e->setSalary(salary);

    refreshTable();
}

//
// ----------------------- DELETE -----------------------
//
void MainWindow::on_btnDelete_clicked() {
    bool ok;
    int id = QInputDialog::getInt(this, "Delete", "Enter ID to delete:", 0, 0, 1000000, 1, &ok);
    if (!ok) return;

    auto e = manager.findById(id);
    if (!e) {
        QMessageBox::information(this, "Delete", "Employee not found");
        return;
    }

    manager.removeById(id);
    refreshTable();
}

//
// ----------------------- SAVE TO FILES -----------------------
//
void MainWindow::on_btnSave_clicked()
{
    manager.saveToFiles();

    QMessageBox::information(this, "Saved",
                             "Saved to:\n- employees.csv\n- developers.csv\n- managers.csv");
}

//
// ----------------------- CHANGE POST -----------------------
//
void MainWindow::on_btnChangePost_clicked() {
    bool ok;
    int id = QInputDialog::getInt(this, "Change Post", "Enter ID:", 0, 0, 1000000, 1, &ok);
    if (!ok) return;

    auto e = manager.findById(id);
    if (!e) {
        QMessageBox::information(this, "Change Post", "Employee not found");
        return;
    }

    QStringList posts = {"Employee","Developer","Manager"};
    QString newPost = QInputDialog::getItem(this, "Change Post", "New Post:", posts, 0, false, &ok);
    if (!ok) return;

    int idx = -1;
    for (int i = 0; i < manager.employees.size(); ++i) {
        if (manager.employees[i]->getId() == id) { idx = i; break; }
    }
    if (idx == -1) return;

    int curId = e->getId();
    QString name = e->getName();
    double sal = e->getSalary();

    if (newPost == "Developer")
        manager.employees[idx] = std::make_shared<Developer>(curId,name,sal);
    else if (newPost == "Manager")
        manager.employees[idx] = std::make_shared<Manager>(curId,name,sal);
    else
        manager.employees[idx] = std::make_shared<Employee>(curId,name,newPost,sal);

    refreshTable();
}
