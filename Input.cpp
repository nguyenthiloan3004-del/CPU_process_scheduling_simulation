#include "Input.h"
#include <iostream>
#include <fstream>
#include <limits>
using namespace std;
bool checkInput(const vector<Process>& processes, int q) {
    // Kiem tra danh sach rong
    if (processes.empty()) {
        cout << "Danh sach tien trinh khong duoc rong!\n";
        return false;
    } 
    // Kiem tra Time Quantum
    if (q <= 0) {
        cout << "Time Quantum phai lon hon 0!\n";
        return false;
    }
    // Duyet tung tien trinh
    for (int i = 0; i < processes.size(); i++) {
        if (processes[i].pid.empty()) {
            cout << "PID khong duoc de trong!\n";
            return false;
        }
        if (processes[i].at < 0) {
            cout << "Arrival Time khong duoc am!\n";
            return false;
        }
        if (processes[i].bt <= 0) {
            cout << "Burst Time phai lon hon 0!\n";
            return false;
        }
        // Kiem tra PID trung nhau
        for (int j = i + 1; j < processes.size(); j++) {
            if (processes[i].pid == processes[j].pid) {
                cout << "PID bi trung!\n";
                return false;
            }
        }
    }
    return true;
}
//=======================
bool inputFromKeyboard(vector<Process>& processes, int& q) {
    int n, tempQ;
    while (true) {
        cout << "Nhap so tien trinh va Time Quantum: ";
        if (!(cin >> n >> tempQ)) {
            cout << "Du lieu nhap khong hop le! Vui long nhap lai so nguyen.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (n <= 0 || tempQ <= 0) {
            cout << "So tien trinh va Time Quantum phai lon hon 0! Vui long nhap lai.\n";
            continue;
        }
        break; 
    }
    // -----------------------------------------
    vector<Process> tempProcesses;
    for (int i = 0; i < n; i++) {
        Process p;
        cout << "Nhap PID, Arrival Time, Burst Time (tien trinh " << i + 1 << "): ";
        if (!(cin >> p.pid >> p.at >> p.bt)) {
            cout << "Du lieu tien trinh khong hop le!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return false;
        }
        tempProcesses.push_back(p);
    }
    if (!checkInput(tempProcesses, tempQ)) {
        return false;
    }
    processes = tempProcesses;
    q = tempQ;
    return true;
}
//=============================
bool inputFromFile(const string& filename, vector<Process>& processes, int& q) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Khong the mo file!\n";
        return false;
    }
    int n, tempQ;
    if (!(file >> n >> tempQ)) {
        cout << "Du lieu dau file khong hop le!\n";
        file.close();
        return false;
    }
    if (n <= 0 || tempQ <= 0) {
        cout << "So tien trinh va Time Quantum phai lon hon 0!\n";
        file.close();
        return false;
    }
    vector<Process> tempProcesses;
    for (int i = 0; i < n; i++) {
        Process p;
        if (!(file >> p.pid >> p.at >> p.bt)) {
            cout << "Du lieu tien trinh trong file khong hop le!\n";
            file.close();
            return false;
        }
        tempProcesses.push_back(p);
    }
    string extra;
    if (file >> extra) {
        cout << "File co du lieu thua!\n";
         file.close();
         return false;
}
    file.close();
    if (!checkInput(tempProcesses, tempQ)) {
        return false;
    }
    processes = tempProcesses;
    q = tempQ;
    return true;
}