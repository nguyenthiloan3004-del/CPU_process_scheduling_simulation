#include "FCFS.h"
#include <algorithm>

FCFSResult runFCFS(std::vector<Process> processes) {
    FCFSResult result;

    // Sap xep theo Arrival Time tang dan, giu nguyen thu tu neu bang nhau
    std::stable_sort(processes.begin(), processes.end(),
        [](const Process& a, const Process& b) {
            return a.at < b.at;
        });

    int currentTime = 0;
    double totalTAT = 0.0, totalWT = 0.0, totalRT = 0.0;

    for (auto& p : processes) {
        // Xu ly truong hop CPU roi khi chua co tien trinh den
        if (currentTime < p.at) {
            result.gantt.push_back({"IDLE", currentTime, p.at});
            currentTime = p.at;
        }

        int start = currentTime;
        p.ct = start + p.bt;
        p.tat = p.ct - p.at;
        p.wt = p.tat - p.bt;
        p.rt = start - p.at;

        result.gantt.push_back({p.pid, start, p.ct});

        currentTime = p.ct;
        totalTAT += p.tat;
        totalWT += p.wt;
        totalRT += p.rt;
    }

    int n = static_cast<int>(processes.size());
    if (n > 0) {
        result.avgTAT = totalTAT / n;
        result.avgWT = totalWT / n;
        result.avgRT = totalRT / n;
    }

    result.processes = processes;
    return result;
}
