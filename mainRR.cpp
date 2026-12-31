#include "round_robin.h"

#include <iomanip>
#include <iostream>

int main() {
    int n, quantum;
    std::cout << "So tien trinh: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Du lieu khong hop le\n";
        return 1;
    }

    std::vector<Process> processes(n);
    for (int i = 0; i < n; i++) {
        processes[i].pid = "P" + std::to_string(i + 1);
        std::cout << processes[i].pid << " - arrival time va burst time: ";
        if (!(std::cin >> processes[i].at >> processes[i].bt) ||
            processes[i].at < 0 || processes[i].bt <= 0) {
            std::cerr << "Du lieu khong hop le\n";
            return 1;
        }
    }

    std::cout << "Quantum: ";
    if (!(std::cin >> quantum) || quantum <= 0) {
        std::cerr << "Du lieu khong hop le\n";
        return 1;
    }

    RRResult result = runRoundRobin(processes, quantum);

    std::cout << "\nBieu do Gantt:\n";
    for (const GanttSegment& s : result.gantt)
        std::cout << "[" << s.start << "-" << s.end << ": " << s.pid << "] ";

    std::cout << "\n\nPID    AT    BT    CT   TAT    WT    RT\n";
    for (const Process& p : result.processes) {
        std::cout << std::left << std::setw(4) << p.pid << std::right
                  << std::setw(5) << p.at << std::setw(6) << p.bt << std::setw(6) << p.ct
                  << std::setw(6) << p.tat << std::setw(6) << p.wt << std::setw(6) << p.rt << "\n";
    }

    std::cout << std::fixed << std::setprecision(2)
              << "\nTAT trung binh: " << result.avgTAT
              << "\nWT trung binh:  " << result.avgWT
              << "\nRT trung binh:  " << result.avgRT
              << "\nSo lan chuyen ngu canh: " << result.contextSwitches << "\n";
}
