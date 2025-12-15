#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <clocale>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;
class Employee {
private:
    string name;
    int id;
    double salary;

public:
    Employee(string n = "", int i = 0, double s = 0.0) : name(n), id(i), salary(s) {}
    string getName() const { 
        return name; }
    int getId() const { 
        return id; }
    virtual double getSalary() const { 
        return salary; }
    void setSalary(double newSalary) { 
        salary = newSalary; }
};

bool isValidEmployeeData(const string& name, int id, double salary) {
    if (name.empty()) {
        cout << "Ошибка имя не может быть пустым" << endl;
        return false;
    }
    if (id <= 0) {
        cout << "Ошибка ID должен быть положительным числом" << endl;
        return false;
    }
    if (salary < 0) {
        cout << "Ошибка зарплата не может быть отрицательной" << endl;
        return false;
    }
    return true;
}

void saveToFile(const vector<Employee>& employees, const string& filename) {
    ofstream file(filename);
    if (!file) {
        cout << "Не удалось открыть файл" << endl;
        return;
    }

    for (const auto& emp : employees) {
        file << emp.getId() << " "
            << emp.getName() << " "
            << emp.getSalary() << endl;
    }
    file.close();
    cout << "Данные сохранены в файл: " << filename << endl;
}

class Manager : public Employee {
private:
    string department;

public:
    Manager(string n, int i, double s, string dept) : Employee(n, i, s), department(dept) {
    }
    double getSalary() const override {
        return Employee::getSalary() * 1.1;
    }
    string getDepartment() const { return department; }
};

int main() {
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    setlocale(LC_ALL, "Russian");
    vector<Employee> employees;
    cout << "Ввод данных о 3 сотрудниках" << endl;
    for (int i = 0; i < 3; i++) {
        string name;
        int id;
        double salary;

        cout << "\nСотрудник " << i + 1 << ":" << endl;
        cout << "Введите имя: ";
        getline(cin, name);
        cout << "Введите ID: ";
        cin >> id;
        cout << "Введите зарплату: ";
        cin >> salary;
        cin.ignore();
        if (isValidEmployeeData(name, id, salary)) {
            employees.push_back(Employee(name, id, salary));
        }
        else {
            cout << "Сотрудник не добавлен" << endl;
        }
    }
    cout << "\nСписок всех сотрудников\n";
    for (const auto& emp : employees) {
        cout << "ID: " << emp.getId() << " Name: " << emp.getName() << " Salary: " << emp.getSalary() << endl;
    }
    saveToFile(employees, "employees.txt");

    cout << "\nДемонстрация полиморфизма\n";
    Employee* employeesPoly[4];
    employeesPoly[0] = new Employee("Иван Пупкин", 1, 50000);
    employeesPoly[1] = new Employee("Владос Подпинориков", 2, 55555);
    employeesPoly[2] = new Manager("Саша Сотка", 3, 100000, "Продажи");
    employeesPoly[3] = new Manager("Оля Хромаянога", 4, 75300, "Маркетинг");
    for (int i = 0; i < 4; i++) {
        cout << "Зарплата сотрудника " << employeesPoly[i]->getName()
            << ": " << employeesPoly[i]->getSalary() << endl;
    }
    return 0;
}