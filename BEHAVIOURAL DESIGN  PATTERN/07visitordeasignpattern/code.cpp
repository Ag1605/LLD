
#include <iostream>
using namespace std;

// Forward declarations
class Developer;
class Manager;

// Visitor interface
// It declares operations for every concrete employee type.
class EmployeeVisitor {
public:
    virtual void visit(Developer& developer) = 0;
    virtual void visit(Manager& manager) = 0;

    virtual ~EmployeeVisitor() {}
};

// Base Employee class
class Employee {
public:
    // Every employee must accept a visitor.
    virtual void accept(EmployeeVisitor& visitor) = 0;

    virtual ~Employee() {}
};

// Concrete Element: Developer
class Developer : public Employee {
private:
    string name;
    double salary;

public:
    Developer(string name, double salary) {
        this->name = name;
        this->salary = salary;
    }

    // Getter methods allow visitors to access employee data.
    string getName() {
        return name;
    }

    double getSalary() {
        return salary;
    }

    // Accept the visitor.
    // This calls visit(Developer&).
    void accept(EmployeeVisitor& visitor) override {
        visitor.visit(*this);
    }
};

// Concrete Element: Manager
class Manager : public Employee {
private:
    string name;
    double salary;

public:
    Manager(string name, double salary) {
        this->name = name;
        this->salary = salary;
    }

    string getName() {
        return name;
    }

    double getSalary() {
        return salary;
    }

    // Accept the visitor.
    // This calls visit(Manager&).
    void accept(EmployeeVisitor& visitor) override {
        visitor.visit(*this);
    }
};

// Concrete Visitor
// This visitor calculates the salary report.
class SalaryVisitor : public EmployeeVisitor {
public:
    // Operation for Developer
    void visit(Developer& developer) override {
        double bonus = developer.getSalary() * 0.10;

        cout << "Developer: " << developer.getName() << endl;
        cout << "Base Salary: " << developer.getSalary() << endl;
        cout << "Bonus: " << bonus << endl;
        cout << "Total Salary: "
             << developer.getSalary() + bonus << endl;

        cout << "----------------------" << endl;
    }

    // Operation for Manager
    void visit(Manager& manager) override {
        double bonus = manager.getSalary() * 0.20;

        cout << "Manager: " << manager.getName() << endl;
        cout << "Base Salary: " << manager.getSalary() << endl;
        cout << "Bonus: " << bonus << endl;
        cout << "Total Salary: "
             << manager.getSalary() + bonus << endl;

        cout << "----------------------" << endl;
    }
};

int main() {
    // Create concrete employee objects.
    Developer developer("Akash", 50000);
    Manager manager("Rahul", 80000);

    // Create the visitor object.
    SalaryVisitor salaryVisitor;

    // Apply the visitor to the Developer.
    developer.accept(salaryVisitor);

    // Apply the visitor to the Manager.
    manager.accept(salaryVisitor);

    return 0;
}
