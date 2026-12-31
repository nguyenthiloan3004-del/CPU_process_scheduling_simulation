#include "Interface.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <map>

using namespace std;

void printHeader() {
    cout << "\n==========================================================\n";
    cout << "     MO PHONG DIEU PHOI TIEN TRINH CPU (DE TAI 01)        \n";
    cout << "==========================================================\n";
}

int showMainMenu() {
    cout << "\n---------------------- MENU CHINH ------------------------\n";
    cout << "1. Nhap danh sach tien trinh tu ban phim\n";
    cout << "2. Doc danh sach tien trinh tu file (.txt)\n";
    cout << "3. Xem danh sach tien trinh & Time Quantum hien tai\n";
    cout << "4. Thay doi Time Quantum (q)\n";
    cout << "5. Chay thuat toan FCFS\n";
    cout << "6. Chay thuat toan Round Robin (RR)\n";
    cout << "7. Chay thuat toan Improved Round Robin (Cai tien)\n";
    cout << "8. So sanh FCFS, Round Robin va Improved Round Robin\n";
    cout << "0. Thoat chuong trinh\n";
    cout << "----------------------------------------------------------\n";
    cout << "Chon chuc nang: ";

    int choice;
    while (!(cin >> choice)) {
        cout << "Vui long nhap mot so nguyen: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return choice;
}

void printProcessList(const vector<Process>& processes, int q) {
    if (processes.empty()) {
        cout << "\n[!] Chua co du lieu tien trinh. Vui long nhap (1) hoac doc file (2)!\n";
        return;
    }

    cout << "\n>>> DANH SACH TIEN TRINH HIEN TAI (Time Quantum q = " << q << ") <<<\n";
    cout << "+----------+--------------+------------+\n";
    cout << "|   PID    | Arrival (AT) | Burst (BT) |\n";
    cout << "+----------+--------------+------------+\n";
    for (const auto& p : processes) {
        cout << "| " << left << setw(8) << p.pid
             << " | " << right << setw(12) << p.at
             << " | " << right << setw(10) << p.bt << " |\n";
    }
    cout << "+----------+--------------+------------+\n";
}

void printGanttChart(const vector<GanttSegment>& gantt, const string& title) {
    cout << "\n>>> BIEU DO GANTT - " << title << " <<<\n";
    if (gantt.empty()) {
        cout << "(Khong co du lieu)\n";
        return;
    }

    // Dong vien tren
    cout << " ";
    for (const auto& seg : gantt) {
        int width = max(6, static_cast<int>(seg.pid.length()) + 4);
        for (int i = 0; i < width; ++i) cout << "-";
        cout << " ";
    }
    cout << "\n|";

    // Dong ten tien trinh
    for (const auto& seg : gantt) {
        int width = max(6, static_cast<int>(seg.pid.length()) + 4);
        int padLeft = (width - static_cast<int>(seg.pid.length())) / 2;
        int padRight = width - static_cast<int>(seg.pid.length()) - padLeft;
        cout << string(padLeft, ' ') << seg.pid << string(padRight, ' ') << "|";
    }
    cout << "\n ";

    // Dong vien duoi
    for (const auto& seg : gantt) {
        int width = max(6, static_cast<int>(seg.pid.length()) + 4);
        for (int i = 0; i < width; ++i) cout << "-";
        cout << " ";
    }
    cout << "\n";

    // Dong moc thoi gian
    cout << gantt.front().start;
    for (const auto& seg : gantt) {
        int width = max(6, static_cast<int>(seg.pid.length()) + 4);
        string endStr = to_string(seg.end);
        int spaces = width + 1 - static_cast<int>(endStr.length());
        if (spaces < 1) spaces = 1;
        cout << string(spaces, ' ') << endStr;
    }
    cout << "\n";
}

int countContextSwitches(const vector<GanttSegment>& gantt) {
    int switches = 0;
    string lastPid;
    for (const auto& seg : gantt) {
        if (seg.pid == "IDLE" || seg.pid == "Idle") continue;
        if (!lastPid.empty() && seg.pid != lastPid) {
            ++switches;
        }
        lastPid = seg.pid;
    }
    return switches;
}

void printResultTable(const vector<Process>& processes,
                      const vector<GanttSegment>& gantt,
                      double avgTAT, double avgWT, double avgRT,
                      int contextSwitches,
                      const string& algorithmName) {
    printGanttChart(gantt, algorithmName);

    map<string, int> executedTime;
    for (const auto& seg : gantt) {
        if (seg.pid != "IDLE" && seg.pid != "Idle") {
            executedTime[seg.pid] += (seg.end - seg.start);
        }
    }

    cout << "\n>>> BANG KET QUA - " << algorithmName << " <<<\n";
    cout << "+------+-----+-----+-----+-----+-----+-----+----------+\n";
    cout << "| PID  | AT  | BT  | CT  | TAT | WT  | RT  | Kiem tra |\n";
    cout << "+------+-----+-----+-----+-----+-----+-----+----------+\n";

    bool allValid = true;
    for (const auto& p : processes) {
        bool ok = (executedTime[p.pid] == p.bt);
        if (!ok) allValid = false;

        cout << "| " << left << setw(4) << p.pid
             << " | " << right << setw(3) << p.at
             << " | " << right << setw(3) << p.bt
             << " | " << right << setw(3) << p.ct
             << " | " << right << setw(3) << p.tat
             << " | " << right << setw(3) << p.wt
             << " | " << right << setw(3) << p.rt
             << " | " << left << setw(8) << (ok ? "Hop le" : "Loi!") << " |\n";
    }
    cout << "+------+-----+-----+-----+-----+-----+-----+----------+\n";

    cout << fixed << setprecision(2);
    cout << "-> Thoi gian luu lai TB (Avg TAT)    : " << avgTAT << "\n";
    cout << "-> Thoi gian cho TB (Avg WT)         : " << avgWT << "\n";
    cout << "-> Thoi gian dap ung TB (Avg RT)     : " << avgRT << "\n";
    cout << "-> So lan doi tien trinh (Switches)  : " << contextSwitches << "\n";
    cout << "-> Doi chieu tong thoi gian chay/BT  : "
         << (allValid ? "CHINH XAC (Tat ca khop BT)" : "CO SAI LECH!") << "\n";
}

void printComparisonTable(const FCFSResult& fcfsRes,
                          const RRResult& rrRes,
                          const ImprovedRRResult& impRes,
                          int q) {
    int fcfsSwitches = countContextSwitches(fcfsRes.gantt);

    cout << "\n>>> BANG SO SANH FCFS vs ROUND ROBIN (q=" << q << ") vs IMPROVED RR <<<\n";
    cout << "+-----------------------+------------+------------+-----------------+\n";
    cout << "| Tieu chi              |    FCFS    |  RR (q=" << setw(2) << q << ") |   Improved RR   |\n";
    cout << "+-----------------------+------------+------------+-----------------+\n";
    cout << fixed << setprecision(2);
    cout << "| Avg TAT               | " << right << setw(10) << fcfsRes.avgTAT
         << " | " << right << setw(10) << rrRes.avgTAT
         << " | " << right << setw(15) << impRes.avgTAT << " |\n";
    cout << "| Avg WT                | " << right << setw(10) << fcfsRes.avgWT
         << " | " << right << setw(10) << rrRes.avgWT
         << " | " << right << setw(15) << impRes.avgWT << " |\n";
    cout << "| Avg RT                | " << right << setw(10) << fcfsRes.avgRT
         << " | " << right << setw(10) << rrRes.avgRT
         << " | " << right << setw(15) << impRes.avgRT << " |\n";
    cout << "| Context Switches      | " << right << setw(10) << fcfsSwitches
         << " | " << right << setw(10) << rrRes.contextSwitches
         << " | " << right << setw(15) << impRes.contextSwitches << " |\n";
    cout << "+-----------------------+------------+------------+-----------------+\n";
}

void pauseScreen() {
    cout << "\nNhan Enter de tiep tuc...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}
