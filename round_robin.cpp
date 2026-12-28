#include <algorithm>
#include <iomanip>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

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

int main() {
    int n, quantum;
    cout << "So tien trinh: ";
    if (!(cin >> n) || n <= 0) { cerr << "Du lieu khong hop le\n"; return 1; }

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "P" << i + 1 << " - arrival time va burst time: ";
        if (!(cin >> p[i].arrival >> p[i].burst) || p[i].arrival < 0 || p[i].burst <= 0) {
            cerr << "Du lieu khong hop le\n";
            return 1;
        }
        p[i].remaining = p[i].burst;
    }
    cout << "Quantum: ";
    if (!(cin >> quantum) || quantum <= 0) { cerr << "Du lieu khong hop le\n"; return 1; }

    vector<Slice> gantt = roundRobin(p, quantum);

    cout << "\nBieu do Gantt:\n";
    for (const Slice& s : gantt) {
        cout << "[" << s.from << "-" << s.to << ": ";
        if (s.pid == 0) cout << "Idle] ";
        else cout << "P" << s.pid << "] ";
    }

    sort(p.begin(), p.end(), [](const Process& a, const Process& b) { return a.id < b.id; });

    double sumTAT = 0, sumWT = 0, sumRT = 0;
    cout << "\n\nPID    AT    BT    CT   TAT    WT    RT\n";
    for (const Process& x : p) {
        int tat = x.completion - x.arrival;  // thời gian lưu lại
        int wt = tat - x.burst;              // thời gian chờ
        int rt = x.start - x.arrival;        // thời gian đáp ứng
        sumTAT += tat; sumWT += wt; sumRT += rt;
        cout << "P" << left << setw(3) << x.id << right
             << setw(5) << x.arrival << setw(6) << x.burst << setw(6) << x.completion
             << setw(6) << tat << setw(6) << wt << setw(6) << rt << "\n";
    }
    cout << fixed << setprecision(2)
         << "\nTAT trung binh: " << sumTAT / n
         << "\nWT trung binh:  " << sumWT / n
         << "\nRT trung binh:  " << sumRT / n << "\n";
}
