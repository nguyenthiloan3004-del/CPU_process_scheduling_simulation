# BÁO CÁO KIỂM THỬ MODULE ĐẦU VÀO (`Input.h` / `Input.cpp`)

- **Môi trường kiểm thử:** Code::Blocks 25.03, GNU GCC Compiler
- **Phạm vi kiểm thử:** Hàm `inputFromFile()` và `inputFromKeyboard()`
- **Nhánh Git:** `feat/input-testing`
- **Trạng thái chung:** **100% các ca kiểm thử ĐẠT**

---

## 1. Kết quả kiểm thử đọc dữ liệu từ tệp (`inputFromFile()`)

| File test    | Nội dung kiểm thử                        | Kết quả mong đợi | Kết quả thực tế                     | Đánh giá |
| :----------- | :--------------------------------------- | :--------------- | :---------------------------------- | :------: |
| `test01.txt` | Dữ liệu bình thường                      | Đọc thành công   | `q = 2`, đọc đủ 2 tiến trình        | **Đạt**  |
| `test02.txt` | AT không theo thứ tự, CPU có khoảng rảnh | Đọc thành công   | `q = 2`, đọc đủ 3 tiến trình        | **Đạt**  |
| `test03.txt` | Nhiều tiến trình có cùng AT              | Đọc thành công   | `q = 2`, đọc đủ 3 tiến trình        | **Đạt**  |
| `test04.txt` | Chỉ có một tiến trình                    | Đọc thành công   | `q = 1`, đọc đủ 1 tiến trình        | **Đạt**  |
| `test05.txt` | CPU rảnh lúc đầu, Time Quantum lớn       | Đọc thành công   | `q = 10`, đọc đủ 3 tiến trình       | **Đạt**  |
| `test06.txt` | Arrival Time âm                          | Từ chối          | Báo lỗi Arrival Time âm             | **Đạt**  |
| `test07.txt` | Burst Time bằng 0                        | Từ chối          | Báo lỗi Burst Time phải lớn hơn 0   | **Đạt**  |
| `test08.txt` | Hai tiến trình trùng PID                 | Từ chối          | Báo lỗi trùng PID                   | **Đạt**  |
| `test09.txt` | Time Quantum bằng 0                      | Từ chối          | Báo lỗi Time Quantum phải lớn hơn 0 | **Đạt**  |
| `test10.txt` | Thiếu dữ liệu tiến trình                 | Từ chối          | Báo lỗi thiếu dữ liệu tiến trình    | **Đạt**  |
| `test11.txt` | File có dữ liệu thừa                     | Từ chối          | Báo lỗi file có dữ liệu thừa        | **Đạt**  |

---

## 2. Kết quả kiểm thử nhập từ bàn phím (`inputFromKeyboard()`)

| Mã Test  | Dữ liệu đầu vào (Input)               | Kết quả mong đợi                                          | Kết quả thực tế                                                                                                    | Đánh giá |
| :------- | :------------------------------------ | :-------------------------------------------------------- | :----------------------------------------------------------------------------------------------------------------- | :------: |
| **KB01** | Nhập `2 abc` vào ô `n` và `q`         | Báo lỗi sai kiểu dữ liệu, dọn bộ đệm và cho phép nhập lại | _Lần 1:_ Báo lỗi nhưng thoát chương trình.<br>_Lần 2 (sau khi sửa code):_ Báo lỗi và cho phép nhập lại bình thường | **Đạt**  |
| **KB02** | Nhập `n = 0, q = -1`                  | Báo lỗi `n` và `q` phải lớn hơn 0                         | Hiển thị đúng thông báo `So tien trinh va Time Quantum phai lon hon 0!`                                            | **Đạt**  |
| **KB03** | Nhập `p1 -1 0`, `p2 1 2`              | Báo lỗi dữ liệu không hợp lệ do Arrival Time âm           | Hiển thị thông báo `Arrival Time khong duoc am!`                                                                   | **Đạt**  |
| **KB04** | Nhập trùng mã PID: `p1 0 5`, `p1 1 2` | Báo lỗi trùng PID                                         | Hiển thị đúng thông báo `PID bi trung!`                                                                            | **Đạt**  |

> **Ghi chú KB03:** Dữ liệu `P1` đồng thời có Arrival Time âm và Burst Time bằng 0. Kết quả thực tế được ghi theo thông báo lỗi đã quan sát khi kiểm thử.

---

## 3. Ghi nhận cải tiến trong quá trình kiểm thử

- **Vấn đề phát hiện ở KB01:** Ở phiên bản đầu, khi người dùng nhập chuỗi ký tự (`2 abc`) vào biến kiểu `int`, hàm `inputFromKeyboard()` gọi `cin.clear()` và `cin.ignore()` rồi `return false;`, khiến chương trình thoát thay vì cho người dùng nhập lại.
- **Hướng khắc phục:** Bổ sung thư viện `<limits>` và bọc đoạn nhập `n`, `tempQ` bằng vòng lặp `while (true)` kết hợp:
  - `cin.clear()` để xóa cờ trạng thái lỗi của luồng nhập `cin`.
  - `cin.ignore(numeric_limits<streamsize>::max(), '\n')` để loại bỏ các ký tự không hợp lệ còn sót trong bộ đệm bàn phím trước khi yêu cầu người dùng nhập lại.
    Sau khi sửa, chương trình có thể xử lý trường hợp nhập sai kiểu dữ liệu và cho phép người dùng nhập lại thay vì thoát ngay.

---

## 4. Kết luận

Qua quá trình kiểm thử, module đầu vào đã xử lý được các trường hợp dữ liệu hợp lệ và không hợp lệ đối với cả hai chức năng đọc file và nhập từ bàn phím:

- Kiểm thử `inputFromFile()`: **11/11 ca đạt**.
- Kiểm thử `inputFromKeyboard()`: **4/4 ca đạt**.
- Tổng cộng: **15/15 ca kiểm thử đạt** theo kết quả đã ghi nhận.
  Module Input đáp ứng các yêu cầu kiểm tra dữ liệu đầu vào và có thể chuyển sang giai đoạn kiểm thử tích hợp với các thuật toán lập lịch CPU.
