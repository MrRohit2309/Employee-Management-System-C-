#include "datamanager.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

// If you already had implementations for these two, this keeps them as simple helpers.
void DataManager::loadFromCSV(const QString &filename)
{
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Could not open file for reading:" << filename;
        return;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        // simple CSV split (works for simple data without embedded commas/quotes)
        QStringList parts = line.split(',');
        if (parts.size() < 4) continue;

        int id = parts[0].toInt();
        QString name = parts[1];
        QString post = parts[2];
        double salary = parts[3].toDouble();

        // If you have derived classes Developer/Manager, replace this with their constructors.
        auto e = std::make_shared<Employee>(id, name, post, salary);
        employees.append(e);
    }

    file.close();
}

void DataManager::saveToCSV(const QString &filename) const
{
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Could not open file for writing:" << filename;
        return;
    }

    QTextStream out(&file);

    for (const auto &e : employees) {
        // assume Employee::toCSV returns a single-line CSV representation like "id,name,post,salary"
        out << e->toCSV() << '\n';
    }

    file.close();
}

// --- NEW: Save into 3 separate files (employees.csv, developers.csv, managers.csv) ---
void DataManager::saveToFiles() const
{
    const QString empFileName = "employees.csv";
    const QString devFileName = "developers.csv";
    const QString manFileName = "managers.csv";

    QFile empFile(empFileName);
    QFile devFile(devFileName);
    QFile manFile(manFileName);

    if (!empFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Cannot open" << empFileName << "for writing.";
    }
    if (!devFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Cannot open" << devFileName << "for writing.";
    }
    if (!manFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Cannot open" << manFileName << "for writing.";
    }

    QTextStream empOut(&empFile);
    QTextStream devOut(&devFile);
    QTextStream manOut(&manFile);

    for (const auto &e : employees) {
        // Prefer using a virtual postType() method
        QString type = e->postType().toLower();

        QString line = e->toCSV();

        if (type == "employee" || type == "emp") {
            if (empFile.isOpen()) empOut << line << '\n';
        } else if (type == "developer" || type == "dev") {
            if (devFile.isOpen()) devOut << line << '\n';
        } else if (type == "manager" || type == "mgr") {
            if (manFile.isOpen()) manOut << line << '\n';
        } else {
            // Unknown post -> default to employees.csv
            if (empFile.isOpen()) empOut << line << '\n';
        }
    }

    if (empFile.isOpen()) empFile.close();
    if (devFile.isOpen()) devFile.close();
    if (manFile.isOpen()) manFile.close();

    qDebug() << "Saved to files:" << empFileName << devFileName << manFileName;
}

// --- NEW: Load from the three files ---
void DataManager::loadFromFiles()
{
    employees.clear(); // start fresh

    loadSpecificFile("employees.csv", "Employee");
    loadSpecificFile("developers.csv", "Developer");
    loadSpecificFile("managers.csv", "Manager");
}

void DataManager::loadSpecificFile(const QString &filename, const QString &postType)
{
    QFile file(filename);
    if (!file.exists()) {
        qDebug() << "File does not exist (skipping):" << filename;
        return; // nothing to load
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Cannot open file for reading:" << filename;
        return;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split(',');
        if (parts.size() < 4) continue;

        int id = parts[0].toInt();
        QString name = parts[1];
        QString post = parts[2];
        double salary = parts[3].toDouble();

        // If you have Developer/Manager subclasses, create them here instead of Employee.
        // Example (if you have those headers):
        // if (postType == "Developer")
        //     auto e = std::make_shared<Developer>(id, name, salary); // adjust signature
        // else if (postType == "Manager")
        //     auto e = std::make_shared<Manager>(id, name, salary);
        // else
        //     auto e = std::make_shared<Employee>(id, name, post, salary);

        auto e = std::make_shared<Employee>(id, name, post, salary);
        employees.append(e);
    }

    file.close();
    qDebug() << "Loaded from" << filename << "- total employees now:" << employees.size();
}

std::shared_ptr<Employee> DataManager::findById(int id) const
{
    for (const auto &e : employees) {
        if (e->getId() == id) return e;
    }
    return nullptr;
}

void DataManager::removeById(int id)
{
    for (int i = 0; i < employees.size(); ++i) {
        if (employees[i]->getId() == id) {
            employees.removeAt(i);
            return;
        }
    }
}
