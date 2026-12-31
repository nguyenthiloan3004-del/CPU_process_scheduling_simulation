# Mô phỏng điều phối tiến trình CPU

Chương trình C++ mô phỏng và so sánh ba thuật toán điều phối tiến trình CPU trên giao diện Console: `FCFS`, `Round Robin (RR)` và `Improved Round Robin`.

## Dữ liệu đầu vào

Chương trình hỗ trợ nhập từ bàn phím (mục `1`) hoặc đọc từ file `.txt` (mục `2`).

Với nhập tay, dòng đầu là số tiến trình, Time Quantum, sau đó là dòng `PID, Arrival Time, Burst Time`(PID thời_điểm_đến thời_gian_CPU).

```text
4 2
P1 0 5
P2 1 3
P3 2 8
P4 3 1
```

Chương trình từ chối: `n <= 0`, `q <= 0`, thời điểm đến âm, thời gian CPU `<= 0`, trùng `PID`, dữ liệu nhập sai định dạng.

## Kết quả đầu ra

* Biểu đồ Gantt dạng văn bản, có khoảng CPU rỗi (`IDLE`).
* Bảng thời điểm hoàn thành (`CT`), quay vòng (`TAT`), chờ (`WT`), đáp ứng (`RT`).
* Thời gian quay vòng trung bình, chờ trung bình, đáp ứng trung bình và số lần đổi tiến trình (`Switches`).
* Bảng so sánh tổng hợp giữa `FCFS`, `Round Robin` và `Improved Round Robin` (kèm đối chiếu tổng thời gian chạy với `Burst Time`).

## Cách chạy bằng Code::Blocks

Đặt thư mục dự án ở đường dẫn không dấu, không khoảng trắng (ví dụ `C:\CPU_Sim`).

1. Mở Code::Blocks, chọn `File -> New -> Project... -> Console application -> C++`.
2. Đảm bảo trong project chỉ có một file `main.cpp`.
3. Chọn `Project -> Add files...` và thêm các file:
   * Headers: `FCFS.h`, `round_robin.h`, `ImprovedRR.h`, `Input.h`, `Interface.h`
   * Sources: `FCFS.cpp`, `round_robin.cpp`, `ImprovedRR.cpp`, `Input.cpp`, `Interface.cpp`, `main.cpp`
4. Nhấn `Build -> Rebuild` (hoặc `F9`) để biên dịch và chạy.

Không cần thêm các file dữ liệu test trong `01_CPU/` vào project Code::Blocks.

## Kịch bản sử dụng

* `1`: Nhập danh sách tiến trình từ bàn phím.
* `2`: Đọc danh sách tiến trình từ file `.txt` (ví dụ `sample.txt`, `single.txt`, `idle.txt`, `tie.txt`).
* `3`: Xem danh sách tiến trình và `q` hiện tại.
* `4`: Thay đổi Time Quantum (`q`).
* `5`: Chạy thuật toán `FCFS`.
* `6`: Chạy thuật toán `Round Robin (RR)`.
* `7`: Chạy thuật toán `Improved Round Robin`.
* `8`: So sánh cả ba thuật toán.
* `0`: Thoát chương trình.

## Dữ liệu kiểm thử (`01_CPU/`)

* `single.txt`, `sample.txt`, `idle.txt`, `tie.txt`: Kiểm tra các trường hợp cơ bản, CPU rỗi và đến cùng lúc.
* `cpu10.txt`, `cpu100.txt`, `cpu1000.txt`: Kiểm tra với số lượng tiến trình lớn.
* `invalid.txt`: Kiểm tra từ chối dữ liệu lỗi (chương trình giữ nguyên dữ liệu cũ).
* `expected.csv`: Dùng để đối chiếu kết quả đầu ra.
