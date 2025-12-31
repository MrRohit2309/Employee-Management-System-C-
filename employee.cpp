#include "employee.h"

Employee::Employee(int id, QString name, QString post, double salary)
    : id(id), name(name), post(post), salary(salary) {}

Employee::~Employee() = default;

QString Employee::postType() const { return post; }

QString Employee::toCSV() const {
    return QString::number(id) + "," + name + "," + post + "," + QString::number(salary, 'f', 2);
}

int Employee::getId() const { return id; }
QString Employee::getName() const { return name; }
QString Employee::getPost() const { return post; }
double Employee::getSalary() const { return salary; }

void Employee::setName(const QString &n) { name = n; }
void Employee::setPost(const QString &p) { post = p; }
void Employee::setSalary(double s) { salary = s; }

// Developer
Developer::Developer(int id, QString name, double salary)
    : Employee(id, name, "Developer", salary) {}

QString Developer::postType() const { return "Developer"; }

// Manager
Manager::Manager(int id, QString name, double salary)
    : Employee(id, name, "Manager", salary) {}

QString Manager::postType() const { return "Manager"; }
