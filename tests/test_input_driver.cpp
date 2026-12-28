#include <iostream>
#include <string>
#include "Input.h"
using namespace std;
int main() {
    vector<Process> processes;
    int q = 0;
    string filename;
    cout << "Nhap ten file test: ";
    getline(cin, filename);
    if (inputFromFile(filename, processes, q)) {
        cout << "\nDoc file thanh cong!\n";
        cout << "Time Quantum: " << q << endl;
        cout << "\nDanh sach tien trinh:\n";
        for (size_t i = 0; i < processes.size(); i++) {
            cout << processes[i].pid << " "
                 << processes[i].at << " "
                 << processes[i].bt << endl;
        }
    }
    else {
        cout << "\nDoc file that bai!\n";
    }
    return 0;
}