#include "round_robin.h"

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <queue>

RRResult runRoundRobin(std::vector<Process> processes, int quantum) {
    RRResult result;
    if (processes.empty() || quantum <= 0) return result;
    for (const Process& p : processes)
        if (p.at < 0 || p.bt <= 0) return result;  // dữ liệu không hợp lệ

    const std::size_t n = processes.size();

    // Thứ tự theo thời điểm đến, vẫn giữ nguyên thứ tự của processes
    std::vector<std::size_t> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) {
        return processes[a].at < processes[b].at;
    });

    std::vector<int> remaining(n);
    std::vector<bool> started(n, false);
    for (std::size_t i = 0; i < n; i++) remaining[i] = processes[i].bt;

    std::queue<std::size_t> ready;
    std::size_t next = 0, done = 0;
    int time = 0;
    std::string lastPid;
    bool hasLast = false;

    auto admit = [&]() {
        while (next < n && processes[order[next]].at <= time)
            ready.push(order[next++]);
    };

    while (done < n) {
        admit();
        if (ready.empty()) {  // CPU rảnh
            int arrival = processes[order[next]].at;
            result.gantt.push_back({"Idle", time, arrival});
            time = arrival;
            hasLast = false;  // chạy lại sau khi rảnh không tính là chuyển ngữ cảnh
            continue;
        }

        std::size_t i = ready.front();
        ready.pop();
        Process& cur = processes[i];

        if (!started[i]) {
            started[i] = true;
            cur.rt = time - cur.at;
        }
        if (hasLast && lastPid != cur.pid) result.contextSwitches++;
        lastPid = cur.pid;
        hasLast = true;

        int run = std::min(quantum, remaining[i]);
        result.gantt.push_back({cur.pid, time, time + run});
        time += run;
        remaining[i] -= run;

        admit();  // tiến trình mới đến vào hàng đợi trước

        if (remaining[i] > 0) {
            ready.push(i);
        } else {
            cur.ct = time;
            cur.tat = cur.ct - cur.at;
            cur.wt = cur.tat - cur.bt;
            done++;
        }
    }

    for (const Process& p : processes) {
        result.avgTAT += p.tat;
        result.avgWT += p.wt;
        result.avgRT += p.rt;
    }
    result.avgTAT /= n;
    result.avgWT /= n;
    result.avgRT /= n;
    result.processes = processes;
    return result;
}
