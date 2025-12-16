#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

class Employee {
private:
    string name;
    int id;
    double salary;

public:
    Employee() : name(""), id(0), salary(0.0) {}

    Employee(string n, int i, double s) : name(n), id(i), salary(s) {}

    string getName() const {return name; }
    int getId() const { return id; }
    virtual double getSalary() const { return salary; }

    void setSalary(double nSalary) { salary = nSalary; }
};


bool isValidEmployeeData(const string& name, int id, double salary) {
    if (name.empty()) {
        cout << "имя пустое" << endl;
        return false;
    }
    if (id <= 0) {
        cout << "ID должен быть больше 0" << endl;
        return false;
    }
    if (salary < 0) {
        cout << "зарплата не меньше нуля" << endl;
        return false;
    }
    return true;
}

void saveToFile(const Employee employees[], int size, const string& filename) {
    ofstream file(filename);
    
    for (int i = 0; i < size; i++) {
        file << employees[i].getId() << " " << employees[i].getName() << " " << employees[i].getSalary() << endl;
    }
    
    file.close();
}


class Manager : public Employee {
private:
    string department;

public:
    Manager() : Employee(), department("") {}

    Manager(string n, int i, double s, string d) 
        : Employee(n, i, s), department(d) {}
    
    double getSalary() const override {
        return Employee::getSalary() * 1.1;
    }
    
    string getDepartment() const { return department; }
};

int main() {
    const int empcount = 3;
    Employee* employees[empcount];
    int createdCount = 0;
    
    while (createdCount < empcount) {
        cout << "\nСотрудник " << createdCount + 1 << ":" << endl;
        
        string name;
        int id;
        double salary;
        
        cout << "имя: ";
        getline(cin, name);
        
        cout << "ID: ";
        cin >> id;
        
        cout << "зарплата: ";
        cin >> salary;
        
        
        if (isValidEmployeeData(name, id, salary)) {
            employees[createdCount] = Employee(name, id, salary);
            createdCount++;
            cout << "успешно" << endl;
        } else {
            cout << "добавьте снова" << endl;
        }
    }
    
    for (int i = 0; i < empcount; i++) {
        cout << "ID: " << employees[i].getId() 
             << ", Name: " << employees[i].getName() 
             << ", Salary: " << employees[i].getSalary() << endl;
    }
    
    saveToFile(employees, empcount, "employees.txt");
    
    
    const int exampcount = 4;
    Employee* staff[exampcount];
    
    staff[0] = new Employee("Родион Петров", 11, 70000);
    staff[1] = new Employee("Геннадий Ослов", 12, 60000);
    
    staff[2] = new Manager("Рифат Гардиев", 21, 70000, "Отдел продаж");
    staff[3] = new Manager("Алексей Соловьев", 22, 80000, "Отдел маркетинга");
    
    cout << "зарплаты:" << endl;
    for (int i = 0; i < exampcount; i++) {
        cout << "Сотрудник " << i+1 << ": " 
             << staff[i]->getSalary() << " р." << endl;
    }
    
    return 0;
}