#include "ImprovedRR.h"
#include <algorithm>
#include <vector>

ImprovedRRResult runImprovedRR(std::vector<Process> processes) {
    ImprovedRRResult result;
    int n = static_cast<int>(processes.size());
    if (n == 0) {
        return result;
    }

    // Sap xep tien trinh theo thoi diem den (giu nguyen thu tu nhap neu den cung luc)
    std::stable_sort(processes.begin(), processes.end(),
        [](const Process& a, const Process& b) {
            return a.at < b.at;
        });

    std::vector<int> remaining(n);
    std::vector<int> firstStart(n, -1);
    for (int i = 0; i < n; ++i) {
        remaining[i] = processes[i].bt;
    }

    std::vector<int> readyQueue;
    int currentTime = 0;
    int completed = 0;
    int nextIdx = 0;

    while (completed < n) {
        // Dua tat ca tien trinh da den tinh den currentTime vao hang doi san sang
        while (nextIdx < n && processes[nextIdx].at <= currentTime) {
            readyQueue.push_back(nextIdx);
            ++nextIdx;
        }

        // Xu ly truong hop CPU roi (IDLE)
        if (readyQueue.empty()) {
            int nextArrival = processes[nextIdx].at;
            result.gantt.push_back({"IDLE", currentTime, nextArrival});
            currentTime = nextArrival;

            while (nextIdx < n && processes[nextIdx].at <= currentTime) {
                readyQueue.push_back(nextIdx);
                ++nextIdx;
            }
        }

        // Buoc 1: Sap xep hang doi san sang theo thoi gian con lai tang dan
        std::stable_sort(readyQueue.begin(), readyQueue.end(),
            [&remaining](int a, int b) {
                return remaining[a] < remaining[b];
            });

        // Buoc 2: Tinh Dynamic Time Quantum bang Trung vi (Median) cua hang doi hien tai
        int m = static_cast<int>(readyQueue.size());
        int quantum = 1;
        if (m % 2 == 1) {
            quantum = remaining[readyQueue[m / 2]];
        } else {
            quantum = (remaining[readyQueue[m / 2 - 1]] + remaining[readyQueue[m / 2]] + 1) / 2;
        }
        if (quantum < 1) {
            quantum = 1;
        }

        // Lay danh sach tien trinh cua vong hien tai de dam bao moi tien trinh deu duoc chay
        std::vector<int> currentRound = readyQueue;
        readyQueue.clear();

        // Buoc 3: Thuc thi tung tien trinh trong vong voi nguong chay not (Smart Threshold)
        for (int idx : currentRound) {
            if (firstStart[idx] == -1) {
                firstStart[idx] = currentTime;
            }

            int execTime = 0;
            if (remaining[idx] <= quantum) {
                execTime = remaining[idx];
            } else {
                int remAfter = remaining[idx] - quantum;
                // Neu phan du con lai <= quantum / 2 thi cho chay not de giam chuyen ngu canh
                if (remAfter <= quantum / 2) {
                    execTime = remaining[idx];
                } else {
                    execTime = quantum;
                }
            }

            int start = currentTime;
            int end = currentTime + execTime;

            // Gop doan Gantt neu cung mot tien trinh chay lien tiep
            if (!result.gantt.empty() && result.gantt.back().pid == processes[idx].pid) {
                result.gantt.back().end = end;
            } else {
                result.gantt.push_back({processes[idx].pid, start, end});
            }

            currentTime = end;
            remaining[idx] -= execTime;

            // Cap nhat cac tien trinh moi den trong luc CPU dang chay
            while (nextIdx < n && processes[nextIdx].at <= currentTime) {
                readyQueue.push_back(nextIdx);
                ++nextIdx;
            }

            if (remaining[idx] == 0) {
                ++completed;
                processes[idx].ct = currentTime;
                processes[idx].tat = processes[idx].ct - processes[idx].at;
                processes[idx].wt = processes[idx].tat - processes[idx].bt;
                processes[idx].rt = firstStart[idx] - processes[idx].at;
            } else {
                readyQueue.push_back(idx);
            }
        }
    }

    // Tinh gia tri trung binh TAT, WT, RT
    double totalTAT = 0.0, totalWT = 0.0, totalRT = 0.0;
    for (const auto& p : processes) {
        totalTAT += p.tat;
        totalWT += p.wt;
        totalRT += p.rt;
    }

    result.avgTAT = totalTAT / n;
    result.avgWT = totalWT / n;
    result.avgRT = totalRT / n;

    // Dem so lan doi tien trinh (bo qua khoang IDLE)
    std::string lastPid;
    for (const auto& g : result.gantt) {
        if (g.pid == "IDLE") {
            continue;
        }
        if (!lastPid.empty() && g.pid != lastPid) {
            ++result.contextSwitches;
        }
        lastPid = g.pid;
    }

    result.processes = processes;
    return result;
}