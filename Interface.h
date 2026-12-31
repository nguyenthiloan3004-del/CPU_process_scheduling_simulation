#ifndef INTERFACE_H
#define INTERFACE_H

#include "FCFS.h"
#include "ImprovedRR.h"
#include "round_robin.h"
#include <vector>
#include <string>

void printHeader();
int showMainMenu();
void printProcessList(const std::vector<Process>& processes, int q);
void printGanttChart(const std::vector<GanttSegment>& gantt, const std::string& title);
void printResultTable(const std::vector<Process>& processes,
                      const std::vector<GanttSegment>& gantt,
                      double avgTAT, double avgWT, double avgRT,
                      int contextSwitches,
                      const std::string& algorithmName);
int countContextSwitches(const std::vector<GanttSegment>& gantt);
void printComparisonTable(const FCFSResult& fcfsRes,
                          const RRResult& rrRes,
                          const ImprovedRRResult& impRes,
                          int q);
void pauseScreen();

#endif
