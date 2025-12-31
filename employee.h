#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <QString>

class Employee {
protected:
    int id;
    QString name;
    QString post;
    double salary;
public:
    Employee(int id=0, QString name="", QString post="", double salary=0.0);
    virtual ~Employee();
    virtual QString postType() const;
    virtual QString toCSV() const;
    int getId() const;
    QString getName() const;
    QString getPost() const;
    double getSalary() const;
    void setName(const QString &n);
    void setPost(const QString &p);
    void setSalary(double s);
};

class Developer : public Employee {
public:
    Developer(int id, QString name, double salary);
    QString postType() const override;
};

class Manager : public Employee {
public:
    Manager(int id, QString name, double salary);
    QString postType() const override;
};

#endif // EMPLOYEE_H
