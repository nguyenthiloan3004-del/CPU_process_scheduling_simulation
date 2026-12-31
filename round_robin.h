#ifndef ROUND_ROBIN_H
#define ROUND_ROBIN_H
#include <vector>
#include <string>
#if !defined(FCFS_H) && !defined(IMPROVED_RR_H) && !defined(PROCESS_H)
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
struct RRResult {
   std::vector<Process> processes;
   std::vector<GanttSegment> gantt;
   double avgTAT = 0.0;
   double avgWT = 0.0;
   double avgRT = 0.0;
   int contextSwitches = 0;
};
RRResult runRoundRobin(std::vector<Process> processes, int quantum);
#endif // ROUND_ROBIN_H
