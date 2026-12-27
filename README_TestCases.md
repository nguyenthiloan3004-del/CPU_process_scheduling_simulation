# Đề xuất Test Case tự tạo cho phần Đánh giá & Kiểm thử

Theo yêu cầu đề bài (*kiểm thử ít nhất 5 trường hợp, trong đó có ít nhất 2 trường hợp nhóm tự xây dựng, và giải thích khi nào cải tiến có ích / chưa hiệu quả*), nhóm giữ nguyên bộ dữ liệu gốc trong `01_CPU/` và bổ sung thêm **2 test case** theo đúng định dạng chuẩn (`n q` ở dòng đầu, `PID AT BT` ở các dòng sau).

---

## Test Case 1: Tiến trình ngắn – dài xen kẽ (`custom_mixed.txt`)
* **Mục đích:** Chứng minh trường hợp **ImprovedRR (DQRRR + Ngưỡng chạy nốt) có lợi rõ rệt** so với FCFS và Round Robin gốc.
* **Đặc điểm dữ liệu:** Có tiến trình rất dài đến sớm xen kẽ nhiều tiến trình ngắn đến gần nhau.
  * **FCFS** sẽ bị hiệu ứng đoàn tàu (tiến trình ngắn phải chờ tiến trình dài chạy xong).
  * **RR gốc (`q = 4`)** phải chuyển ngữ cảnh nhiều lần và các tiến trình ngắn vẫn phải xếp sau tiến trình dài.
  * **ImprovedRR** sắp xếp hàng đợi theo thời gian còn lại tăng dần, tính `quantum` động theo trung vị và cho chạy nốt khi phần dư nhỏ $\rightarrow$ giảm mạnh `avgWT`, `avgTAT` và số lần đổi tiến trình, đồng thời vẫn đảm bảo tiến trình dài được phục vụ trong cùng vòng.

```text
6 4
P1 0 24
P2 1 3
P3 2 2
P4 3 18
P5 4 4
P6 5 2
```

---

## Test Case 2: Tiến trình có Burst Time gần đều & đến rải rác (`custom_uniform.txt`)
* **Mục đích:** Chứng minh trường hợp **ImprovedRR chưa tạo ra khác biệt hoặc chưa đem lại lợi ích rõ rệt**.
* **Đặc điểm dữ liệu:** Các tiến trình có `Burst Time` gần bằng nhau (`5` hoặc `6`) và đến cách nhau đủ xa hoặc ít chồng chéo.
  * Vì các tiến trình có độ dài gần tương đương, việc sắp xếp hàng đợi và tính `quantum` động theo trung vị gần như cho ra lịch chạy tương đương với **FCFS** hoặc **RR gốc** (khi `q` phù hợp).
  * Trong trường hợp này, ImprovedRR không giảm được nhiều thời gian chờ nhưng lại tốn thêm chi phí tính toán sắp xếp hàng đợi và cập nhật `quantum` ở mỗi vòng.

```text
5 6
P1 0 5
P2 4 6
P3 10 5
P4 16 6
P5 22 5
```