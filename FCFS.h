#ifndef FCFS_H
#define FCFS_H

#include <vector>
#include <string>

struct Process {
    std::string pid;
    int at;          // Arrival Time
    int bt;          // Burst Time
    int ct = 0;      // Completion Time
    int tat = 0;     // Turnaround Time
    int wt = 0;      // Waiting Time
    int rt = 0;      // Response Time
};

struct GanttSegment {
    std::string pid; // Ma tien trinh hoac "IDLE"
    int start;       // Thoi diem bat dau
    int end;         // Thoi diem ket thuc
};

struct FCFSResult {
    std::vector<Process> processes;
    std::vector<GanttSegment> gantt;
    double avgTAT = 0.0;
    double avgWT = 0.0;
    double avgRT = 0.0;
};

FCFSResult runFCFS(std::vector<Process> processes);

#endif
