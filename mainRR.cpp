#include "round_robin.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
using namespace std;

int main() {
    int n, quantum;
    cout << "So tien trinh: ";
    if (!(cin >> n) || n <= 0) { cerr << "Du lieu khong hop le\n"; return 1; }

    vector<RR::Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "P" << i + 1 << " - arrival time va burst time: ";
        if (!(cin >> p[i].arrival >> p[i].burst) || p[i].arrival < 0 || p[i].burst <= 0) {
            cerr << "Du lieu khong hop le\n";
            return 1;
        }
        p[i].remaining = p[i].burst;
    }
    cout << "Quantum: ";
    if (!(cin >> quantum) || quantum <= 0) { cerr << "Du lieu khong hop le\n"; return 1; }

    vector<RR::Slice> gantt = RR::roundRobin(p, quantum);

    cout << "\nBieu do Gantt:\n";
    for (const RR::Slice& s : gantt) {
        cout << "[" << s.from << "-" << s.to << ": ";
        if (s.pid == 0) cout << "Idle] ";
        else cout << "P" << s.pid << "] ";
    }

    sort(p.begin(), p.end(), [](const RR::Process& a, const RR::Process& b) { return a.id < b.id; });

    double sumTAT = 0, sumWT = 0, sumRT = 0;
    cout << "\n\nPID    AT    BT    CT   TAT    WT    RT\n";
    for (const RR::Process& x : p) {
        int tat = x.completion - x.arrival;  // thời gian lưu lại
        int wt = tat - x.burst;              // thời gian chờ
        int rt = x.start - x.arrival;        // thời gian đáp ứng
        sumTAT += tat; sumWT += wt; sumRT += rt;
        cout << "P" << left << setw(3) << x.id << right
             << setw(5) << x.arrival << setw(6) << x.burst << setw(6) << x.completion
             << setw(6) << tat << setw(6) << wt << setw(6) << rt << "\n";
    }
    cout << fixed << setprecision(2)
         << "\nTAT trung binh: " << sumTAT / n
         << "\nWT trung binh:  " << sumWT / n
         << "\nRT trung binh:  " << sumRT / n << "\n";
}
