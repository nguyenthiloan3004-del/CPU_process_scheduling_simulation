#ifndef ROUND_ROBIN_H
#define ROUND_ROBIN_H

#include <vector>

namespace RR {

struct Process {
    int id;
    int arrival;          // thời điểm đến
    int burst;            // thời gian CPU cần
    int remaining;        // thời gian còn lại
    int start = -1;       // lần đầu được cấp CPU
    int completion = 0;   // thời điểm hoàn thành
};

struct Slice {            // một đoạn trên biểu đồ Gantt
    int pid;              // 0 = CPU rảnh
    int from, to;
};

// Mô phỏng Round Robin, trả về biểu đồ Gantt.
// p bị sắp xếp lại theo arrival và được cập nhật start, completion, remaining.
// Yêu cầu: quantum > 0, burst > 0, arrival >= 0, remaining == burst.
std::vector<Slice> roundRobin(std::vector<Process>& p, int quantum);

}  // namespace RR

#endif // ROUND_ROBIN_H
