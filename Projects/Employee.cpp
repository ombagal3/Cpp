#include <iostream>
#include <string>
using namespace std;

class Employee {
private:
    string name;
    double salary;
    string designation;

public:
    // Public Setters
    void setName(const string& empName) {
        name = empName;
    }

    void setSalary(double empSalary) {
        if (empSalary >= 0) {
            salary = empSalary;
        } else {
            cout << "Invalid salary amount." << endl;
        }
    }

    void setDesignation(const string& empDesignation) {
        designation = empDesignation;
    }

    // Public Getters
    string getName() const {
        return name;
    }

    double getSalary() const {
        return salary;
    }

    string getDesignation() const {
        return designation;
    }
};

int main() {
    Employee emp;

    // Accessing private data indirectly via public setters
    emp.setName("Aarav Patel");
    emp.setDesignation("Senior Software Engineer");
    emp.setSalary(95000.00);

    // Retrieving private data via public getters
    cout << "Employee Name: " << emp.getName() << endl;
    cout << "Designation: " << emp.getDesignation() << endl;
    cout << "Salary: $" << emp.getSalary() << endl;

    return 0;
}