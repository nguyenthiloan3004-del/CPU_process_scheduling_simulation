#include "round_robin.h"
#include <algorithm>
#include <queue>
using namespace std;

namespace RR {

vector<Slice> roundRobin(vector<Process>& p, int quantum) {
    // Sắp theo thời điểm đến (trùng nhau thì giữ thứ tự nhập)
    stable_sort(p.begin(), p.end(), [](const Process& a, const Process& b) {
        return a.arrival < b.arrival;
    });

    vector<Slice> gantt;
    queue<int> ready;     // lưu chỉ số tiến trình
    size_t next = 0, done = 0;
    int time = 0;

    auto admit = [&]() {  // đưa các tiến trình đã đến vào hàng đợi
        while (next < p.size() && p[next].arrival <= time)
            ready.push(next++);
    };

    while (done < p.size()) {
        admit();
        if (ready.empty()) {  // CPU rảnh, nhảy tới tiến trình kế tiếp
            gantt.push_back({0, time, p[next].arrival});
            time = p[next].arrival;
            continue;
        }

        int i = ready.front();
        ready.pop();
        Process& cur = p[i];
        if (cur.start == -1) cur.start = time;

        int run = min(quantum, cur.remaining);
        gantt.push_back({cur.id, time, time + run});
        time += run;
        cur.remaining -= run;

        // Quy ước: tiến trình mới đến vào hàng đợi TRƯỚC tiến trình vừa hết quantum
        admit();

        if (cur.remaining > 0) {
            ready.push(i);
        } else {
            cur.completion = time;
            done++;
        }
    }
    return gantt;
}

}  // namespace RR
