#include <iostream>
#include <iomanip>
#include "FCFS.h"

int main() {
    std::vector<Process> input = {
        {"P2", 4, 3},
        {"P3", 11, 2},
        {"P1", 2, 4}
    };

    FCFSResult res = runFCFS(input);

    std::cout << "PID\tAT\tBT\tCT\tTAT\tWT\tRT\n";
    for (const auto& p : res.processes) {
        std::cout << p.pid << "\t" << p.at << "\t" << p.bt << "\t"
                  << p.ct << "\t" << p.tat << "\t" << p.wt << "\t" << p.rt << "\n";
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nAvg TAT = " << res.avgTAT
              << " | Avg WT = " << res.avgWT
              << " | Avg RT = " << res.avgRT << "\n";

    std::cout << "\nGantt:\n";
    for (const auto& g : res.gantt) {
        std::cout << "[" << g.start << " - " << g.pid << " - " << g.end << "] ";
    }
    std::cout << "\n";

    return 0;
}
