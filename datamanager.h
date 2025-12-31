#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <QVector>
#include <memory>
#include "employee.h"

class DataManager {
public:
    DataManager() = default;
    ~DataManager() = default;

    QVector<std::shared_ptr<Employee>> employees;

    // Old functions (keep them)
    void loadFromCSV(const QString &filename);
    void saveToCSV(const QString &filename) const;

    std::shared_ptr<Employee> findById(int id) const;
    void removeById(int id);

    // NEW FUNCTIONS FOR 3 DIFFERENT FILES
    void saveToFiles() const;     // Saves Emp/Dev/Man separately
    void loadFromFiles();         // Loads Emp/Dev/Man separately

private:
    // Helper for loading a single file
    void loadSpecificFile(const QString &filename, const QString &postType);
};

#endif // DATAMANAGER_H
