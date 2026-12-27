#ifndef IMPROVED_RR_H
#define IMPROVED_RR_H

#include <vector>
#include <string>

// Tranh loi dinh nghia trung struct khi gop chung voi FCFS.h
// Khi nhom merge vao main, nen tach Process va GanttSegment ra file Process.h dung chung
#if !defined(FCFS_H) && !defined(PROCESS_H)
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
#endif

struct ImprovedRRResult {
    std::vector<Process> processes;
    std::vector<GanttSegment> gantt;
    double avgTAT = 0.0;
    double avgWT = 0.0;
    double avgRT = 0.0;
    int contextSwitches = 0;
};

ImprovedRRResult runImprovedRR(std::vector<Process> processes);

#endif