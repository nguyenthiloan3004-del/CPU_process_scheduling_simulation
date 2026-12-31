#include <iostream>
#include <vector>
#include <string>
#include "FCFS.h"
#include "ImprovedRR.h"
#include "round_robin.h"
#include "Input.h"
#include "Interface.h"

using namespace std;

int main() {
    // Khoi tao du lieu mau giong sample.txt trong de bai de demo nhanh
    vector<Process> processes = {
        {"P1", 0, 5},
        {"P2", 1, 2}
    };
    int timeQuantum = 2;

    printHeader();

    while (true) {
        int choice = showMainMenu();

        if (choice == 0) {
            cout << "\nTam biet! Ket thuc mo phong.\n";
            break;
        }

        switch (choice) {
            case 1: {
                if (inputFromKeyboard(processes, timeQuantum)) {
                    cout << "\n[OK] Nhap du lieu thanh cong!\n";
                } else {
                    cout << "\n[!] Nhap du lieu that bai, giu nguyen du lieu cu.\n";
                }
                break;
            }
            case 2: {
                string filename;
                cout << "Nhap duong dan / ten file (vd: sample.txt): ";
                cin >> filename;
                if (inputFromFile(filename, processes, timeQuantum)) {
                    cout << "\n[OK] Doc file thanh cong!\n";
                } else {
                    cout << "\n[!] Doc file that bai, giu nguyen du lieu cu.\n";
                }
                break;
            }
            case 3: {
                printProcessList(processes, timeQuantum);
                break;
            }
            case 4: {
                int newQ;
                cout << "Nhap Time Quantum moi (q > 0): ";
                if (cin >> newQ && newQ > 0) {
                    timeQuantum = newQ;
                    cout << "[OK] Da cap nhat Time Quantum q = " << timeQuantum << "\n";
                } else {
                    cout << "[!] Time Quantum khong hop le!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                break;
            }
            case 5: {
                if (processes.empty()) {
                    cout << "\n[!] Chua co du lieu tien trinh!\n";
                    break;
                }
                FCFSResult res = runFCFS(processes);
                int switches = countContextSwitches(res.gantt);
                printResultTable(res.processes, res.gantt,
                                 res.avgTAT, res.avgWT, res.avgRT,
                                 switches, "FCFS");
                break;
            }
            case 6: {
                if (processes.empty()) {
                    cout << "\n[!] Chua co du lieu tien trinh!\n";
                    break;
                }
                RRResult rrRes = runRoundRobin(processes, timeQuantum);
                printResultTable(rrRes.processes, rrRes.gantt,
                                 rrRes.avgTAT, rrRes.avgWT, rrRes.avgRT,
                                 rrRes.contextSwitches,
                                 "Round Robin (q = " + to_string(timeQuantum) + ")");
                break;
            }
            case 7: {
                if (processes.empty()) {
                    cout << "\n[!] Chua co du lieu tien trinh!\n";
                    break;
                }
                ImprovedRRResult res = runImprovedRR(processes);
                printResultTable(res.processes, res.gantt,
                                 res.avgTAT, res.avgWT, res.avgRT,
                                 res.contextSwitches, "Improved Round Robin");
                break;
            }
            case 8: {
                if (processes.empty()) {
                    cout << "\n[!] Chua co du lieu tien trinh!\n";
                    break;
                }
                FCFSResult fcfsRes = runFCFS(processes);
                RRResult rrRes = runRoundRobin(processes, timeQuantum);
                ImprovedRRResult impRes = runImprovedRR(processes);
                printComparisonTable(fcfsRes, rrRes, impRes, timeQuantum);
                break;
            }
            default:
                cout << "\n[!] Lua chon khong hop le. Vui long chon lai (0 - 8).\n";
                break;
        }
    }

    return 0;
}
