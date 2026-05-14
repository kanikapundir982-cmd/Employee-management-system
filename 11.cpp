#include <iostream>
#include <fstream>
#include <vector>
#include <limits>   // FIX: for cin.ignore
using namespace std;

class Employee {
public:
    int id;
    string name;
    float salary;

    void input() {
        cout << "Enter ID: ";
        cin >> id;

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Salary: ";
        cin >> salary;
    }

    void display() const {
        cout << "ID: " << id
             << " | Name: " << name
             << " | Salary: " << salary << endl;
    }
};

// Load data from file
void loadFromFile(vector<Employee> &empList) {
    ifstream file("employees.txt");

    if (!file) return; // FIX: file check

    Employee e;

    while (file >> e.id) {
        file.ignore(numeric_limits<streamsize>::max(), '\n'); // FIX
        getline(file, e.name);
        file >> e.salary;
        file.ignore(numeric_limits<streamsize>::max(), '\n'); // FIX
        empList.push_back(e);
    }

    file.close();
}

// Save data to file
void saveToFile(const vector<Employee> &empList) {
    ofstream file("employees.txt");

    for (const auto &e : empList) {
        file << e.id << endl;
        file << e.name << endl;
        file << e.salary << endl;
    }

    file.close();
}

// Add Employee
void addEmployee(vector<Employee> &empList) {
    Employee e;
    e.input();
    empList.push_back(e);
    saveToFile(empList);
    cout << "Employee added successfully!\n";
}

// Display Employees
void displayEmployees(const vector<Employee> &empList) {
    if (empList.empty()) {
        cout << "No records found!\n";
        return;
    }

    for (const auto &e : empList) {
        e.display();
    }
}

// Delete Employee
void deleteEmployee(vector<Employee> &empList) {
    int id;
    cout << "Enter ID to delete: ";
    cin >> id;

    for (auto it = empList.begin(); it != empList.end(); ++it) {
        if (it->id == id) {
            empList.erase(it);
            saveToFile(empList);
            cout << "Employee deleted successfully!\n";
            return;
        }
    }

    cout << "Employee not found!\n";
}

// Update Employee
void updateEmployee(vector<Employee> &empList) {
    int id;
    cout << "Enter ID to update: ";
    cin >> id;

    for (auto &e : empList) {
        if (e.id == id) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // FIX

            // cout << "Enter new name: ";
            // getline(cin, e.name);

            cout << "Enter new salary: ";
            cin >> e.salary;

            saveToFile(empList);
            cout << "Employee updated successfully!\n";
            return;
        }
    }

    cout << "Employee not found!\n";
}

// Main Function
int main() {
    vector<Employee> empList;
    loadFromFile(empList);

    int choice;

    do {
        cout << "\n===== Employee Management System =====\n";
        cout << "1. Add Employee\n";
        cout << "2. Display Employees\n";
        cout << "3. Update Employee\n";
        cout << "4. Delete Employee\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addEmployee(empList); break;
            case 2: displayEmployees(empList); break;
            case 3: updateEmployee(empList); break;
            case 4: deleteEmployee(empList); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}