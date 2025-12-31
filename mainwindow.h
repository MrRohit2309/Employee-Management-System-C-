#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include "datamanager.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnAddEmployee_clicked();
    void on_btnAddDeveloper_clicked();
    void on_btnAddManager_clicked();
    void on_btnViewAll_clicked();
    void on_btnSearch_clicked();
    void on_btnUpdate_clicked();
    void on_btnDelete_clicked();
    void on_btnSave_clicked();
    void on_btnChangePost_clicked();

    // ✅ NEW SLOT ADDED
    void on_btnClear_clicked();

private:
    Ui::MainWindow *ui;
    DataManager manager;

    void refreshTable();
    bool idExists(int id) const;
};

#endif // MAINWINDOW_H
