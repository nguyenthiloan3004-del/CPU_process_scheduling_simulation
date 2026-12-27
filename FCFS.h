#ifndef FCFS_H
#define FCFS_H

#include <vector>
#include <string>

struct Process {
    std::string pid;
    int at;
    int bt;
    int ct = 0;
    int tat = 0;
    int wt = 0;
    int rt = 0;
};

struct GanttSegment {
    std::string pid;
    int start;
    int end;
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
