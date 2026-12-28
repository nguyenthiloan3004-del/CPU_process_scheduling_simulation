#include <iostream>
#include <vector>
#include <string>
#include "../Input.h"
using namespace std;
int main() {
    vector<Process> processes;
    int q = 0;
    int choice;
    bool result = false;
    cout << "===== KIEM THU MODULE INPUT =====\n";
    cout << "1. Kiem thu nhap tu file\n";
    cout << "2. Kiem thu nhap tu ban phim\n";
    cout << "Chon cach kiem thu: ";
    // Kiem tra lua chon cua nguoi dung
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Lua chon khong hop le!\n";
        return 0;
    }
    // Kiem thu doc du lieu tu file
    if (choice == 1) {
        string filename;
        cin.ignore(1000, '\n');
        cout << "Nhap ten file test: ";
        getline(cin, filename);
        result = inputFromFile(filename, processes, q);
    }
    // Kiem thu nhap du lieu tu ban phim
    else if (choice == 2) {
        result = inputFromKeyboard(processes, q);
    }
    else {
        cout << "Lua chon khong hop le!\n";
        return 0;
    }
    // Hien thi ket qua kiem thu
    if (result) {
        cout << "\nKiem thu thanh cong!\n";
        cout << "Time Quantum: " << q << endl;
        cout << "\nDanh sach tien trinh:\n";
        for (size_t i = 0; i < processes.size(); i++) {
            cout << processes[i].pid << " "
                 << processes[i].at << " "
                 << processes[i].bt << endl;
        }
    }
    else {
        cout << "\nKiem thu that bai!\n";
    }
    return 0;
}
