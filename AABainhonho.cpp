#include <iostream>
#include <string>
using namespace std;

const int MAX_EMPLOYEES = 100;

class Employee {
private:
    int id;
    string name;
    float salary;

public:
    Employee() {
        id = 0;
        name = "";
        salary = 0;
    }

    Employee(int id, string name, float salary) {
        this->id = id;
        this->name = name;
        this->salary = salary;
    }

    void input() {
        cout << "Nhap ten nhan vien: ";
        cin.ignore();
        getline(cin, name);
        
        cout << "Nhap luong: ";
        cin >> salary;
    }

    void printInfo() {
        cout << "ID: " << id << " - Ten: " << name << " - Luong: " << salary << endl;
    }

    int getId() {
        return id;
    }

    void setSalary(float newSalary) {
        salary = newSalary;
    }

    void setId(int newId) {
        id = newId;
    }
};

class EmployeeManager {
private:
    Employee list[MAX_EMPLOYEES];
    int count;
    int nextId;

public:
    EmployeeManager() {
        count = 0;
        nextId = 3001;
    }

    void addEmployee() {
        if (count >= MAX_EMPLOYEES) {
            cout << "Danh sach da day! Khong the them nhan vien moi." << endl;
            return;
        }
        
        list[count].setId(nextId);
        list[count].input();
        cout << "Da them nhan vien thanh cong! Ma nhan vien: " << nextId << endl;
        
        count++;
        nextId++;
    }

    void showAll() {
        if (count == 0) {
            cout << "Danh sach nhan vien rong!" << endl;
            return;
        }

        cout << "\n===== DANH SACH NHAN VIEN =====" << endl;
        for (int i = 0; i < count; i++) {
            list[i].printInfo();
        }
        cout << "================================" << endl;
    }

    void updateSalaryById() {
        if (count == 0) {
            cout << "Danh sach nhan vien rong!" << endl;
            return;
        }

        int searchId;
        cout << "Nhap ma nhan vien can cap nhat luong: ";
        cin >> searchId;

        bool found = false;
        for (int i = 0; i < count; i++) {
            if (list[i].getId() == searchId) {
                float newSalary;
                cout << "Nhap luong moi: ";
                cin >> newSalary;
                list[i].setSalary(newSalary);
                cout << "Da cap nhat luong thanh cong!" << endl;
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Khong tim thay nhan vien co ID: " << searchId << endl;
        }
    }

    void deleteById() {
        if (count == 0) {
            cout << "Danh sach nhan vien rong!" << endl;
            return;
        }

        int searchId;
        cout << "Nhap ma nhan vien can xoa: ";
        cin >> searchId;

        bool found = false;
        for (int i = 0; i < count; i++) {
            if (list[i].getId() == searchId) {
                for (int j = i; j < count - 1; j++) {
                    list[j] = list[j + 1];
                }
                count--;
                cout << "Da xoa nhan vien thanh cong!" << endl;
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Khong tim thay nhan vien co ID: " << searchId << endl;
        }
    }

    void menu() {
        int choice;
        do {
            cout << "\n--------- MENU ---------" << endl;
            cout << "1. Them nhan vien" << endl;
            cout << "2. Hien thi danh sach" << endl;
            cout << "3. Cap nhat luong" << endl;
            cout << "4. Xoa nhan vien" << endl;
            cout << "5. Thoat" << endl;
            cout << "------------------------" << endl;
            cout << "Nhap lua chon: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    addEmployee();
                    break;
                case 2:
                    showAll();
                    break;
                case 3:
                    updateSalaryById();
                    break;
                case 4:
                    deleteById();
                    break;
                case 5:
                    cout << "Thoat chuong trinh!" << endl;
                    break;
                default:
                    cout << "Lua chon khong hop le! Vui long chon tu 1 den 5." << endl;
                    break;
            }
        } while (choice != 5);
    }
};

int main() {
    EmployeeManager manager;
    manager.menu();
    return 0;
}