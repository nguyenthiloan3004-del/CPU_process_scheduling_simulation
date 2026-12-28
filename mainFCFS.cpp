#include "FCFS.h"
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cout << "So tien trinh: ";
    if (!(cin >> n) || n <= 0) {
        cerr << "Du lieu khong hop le (n phai > 0)\n";
        return 1;
    }

    vector<Process> input(n);
    for (int i = 0; i < n; i++) {
        cout << "Nhap PID, AT, BT cho tien trinh " << i + 1 << ": ";
        if (!(cin >> input[i].pid >> input[i].at >> input[i].bt)) {
            cerr << "Du lieu nhap vao khong hop le\n";
            return 1;
        }
        if (input[i].at < 0 || input[i].bt <= 0) {
            cerr << "AT phai >= 0 va BT phai > 0\n";
            return 1;
        }
    }

    FCFSResult result = runFCFS(input);

    cout << "\n"
         << left << setw(6) << "PID"
         << setw(6) << "AT"
         << setw(6) << "BT"
         << setw(6) << "CT"
         << setw(6) << "TAT"
         << setw(6) << "WT"
         << setw(6) << "RT" << "\n";

    for (const auto& p : result.processes) {
        cout << left << setw(6) << p.pid
             << setw(6) << p.at
             << setw(6) << p.bt
             << setw(6) << p.ct
             << setw(6) << p.tat
             << setw(6) << p.wt
             << setw(6) << p.rt << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "\nAvg TAT = " << result.avgTAT
         << " | Avg WT = " << result.avgWT
         << " | Avg RT = " << result.avgRT << "\n";

    cout << "\nGantt:\n";
    for (const auto& g : result.gantt) {
        cout << "[" << g.start << " - " << g.pid << " - " << g.end << "] ";
    }
    cout << "\n";

    return 0;
}
