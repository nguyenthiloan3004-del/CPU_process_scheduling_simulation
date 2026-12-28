# Mô phỏng điều phối tiến trình CPU: Round Robin

Bài tập lớn môn Cấu trúc dữ liệu và giải thuật (C++17).

> Hiện tại mã nguồn gồm phần **Round Robin**. FCFS và phiên bản cải tiến chưa có trong tệp này.

## Biên dịch và chạy

Yêu cầu trình biên dịch hỗ trợ C++17 (ví dụ `g++`).

```bash
g++ -std=c++17 -O2 -Wall -Wextra round_robin.cpp -o rr
./rr sample.txt        # dùng q trong tệp
./rr cpu10.txt 8       # thay q = 8
```

Trên Windows (PowerShell), chạy bằng `.\rr.exe sample.txt`.
Nếu không truyền tên tệp, chương trình đọc `sample.txt` ở thư mục hiện tại.

## Dữ liệu đầu vào

Dòng đầu là `n q`, sau đó là `n` dòng `PID thời_điểm_đến thời_gian_CPU`.

```text
2 2
P1 0 5
P2 1 2
```

Chương trình từ chối: `q <= 0`, thời điểm đến âm, thời gian CPU `<= 0`, mã trùng, số tiến trình không khớp `n`.

## Kết quả đầu ra

- Biểu đồ Gantt dạng văn bản, có khoảng CPU rỗi (`IDLE`).
- Bảng thời điểm hoàn thành, thời gian chờ, đáp ứng, lưu lại và kiểm tra tổng thời gian chạy.
- Thời gian chờ trung bình, đáp ứng trung bình, số lần đổi tiến trình.

## Quy tắc điều phối

- Hàng đợi sẵn sàng theo FIFO, mỗi lượt chạy tối đa `q`.
- Các tiến trình đến cùng lúc được xếp theo thứ tự trong tệp.
- Tiến trình đến đúng lúc hết lượt vào hàng **trước** tiến trình vừa bị ngắt.

## Kiểm thử

Thời gian chờ trung bình của RR khớp với `expected.csv` (làm tròn 2 chữ số):

| Bộ dữ liệu | sample | single | tie | idle | cpu10 | cpu100 | cpu1000 |
|---|---|---|---|---|---|---|---|
| Chờ TB | 1,50 | 0,00 | 3,33 | 0,00 | 65,30 | 494,24 | 4877,70 |

`invalid.txt` bị từ chối vì `q = 0`.

## Ảnh hưởng của lượng tử (cpu10)

| q | Chờ TB | Đáp ứng TB | Số lần đổi |
|---|---|---|---|
| 2 | 69,10 | 6,20 | 67 |
| 4 | 65,30 | 13,10 | 34 |
| 8 | 63,70 | 24,70 | 20 |
| 16 | 68,90 | 42,30 | 14 |

## Thành viên

| Họ tên | MSSV | Phần việc |
|---|---|---|
| _(điền)_ | _(điền)_ | Round Robin |
| _(điền)_ | _(điền)_ | _(điền)_ |
