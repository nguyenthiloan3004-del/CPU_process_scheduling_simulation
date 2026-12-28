# Mô phỏng điều phối tiến trình CPU: FCFS

## Dữ liệu đầu vào
Dòng đầu là `n`, sau đó là `n` dòng `PID thời_điểm_đến thời_gian_CPU`.

```text
3
P2 4 3
P3 11 2
P1 2 4
```

Chương trình từ chối: `n <= 0`, thời điểm đến âm, thời gian CPU `<= 0`, dữ liệu nhập sai định dạng.

## Kết quả đầu ra
- Biểu đồ Gantt dạng văn bản, có khoảng CPU rỗi (`IDLE`).
- Bảng thời điểm hoàn thành, quay vòng, chờ, đáp ứng.
- Thời gian quay vòng trung bình, chờ trung bình, đáp ứng trung bình.

## Quy tắc điều phối
- Hàng đợi xử lý theo thứ tự thời điểm đến (`AT`) tăng dần (không trưng dụng).
- Các tiến trình đến cùng lúc được giữ nguyên thứ tự nhập (`stable_sort`).
- Nếu CPU rảnh trước khi tiến trình tiếp theo đến, ghi nhận khoảng `IDLE` rồi nhảy thời gian tới `AT`.

## Kiểm thử
Thời gian chờ trung bình của FCFS (làm tròn 2 chữ số):

| Bộ dữ liệu | sample | single | tie | idle | cpu10 | cpu100 | cpu1000 |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| Chờ TB | 0,67 | — | — | — | — | — | — |

`invalid.txt` bị từ chối vì `n <= 0`, `AT < 0` hoặc `BT <= 0`.

## Chi tiết bộ mẫu (`P2(4,3), P3(11,2), P1(2,4)`)
| PID | AT | BT | CT | TAT | WT | RT |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| P1 | 2 | 4 | 6 | 4 | 0 | 0 |
| P2 | 4 | 3 | 9 | 5 | 2 | 2 |
| P3 | 11 | 2 | 13 | 2 | 0 | 0 |

## Thành viên
| Họ tên | MSSV | Phần việc |
| :--- | :---: | :--- |
| *(Nguyễn Tùng Dương)* | *(A53836*) | FCFS |