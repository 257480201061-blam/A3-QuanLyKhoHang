File chạy chính là A3.cpp, bật ISO C++11 trên Dev-C++ 5.11 
Chú thích các file rời kia là module đóng góp ban đầu của từng bạn không phải là bài nộp hoàn chỉnh tuyệt đối!

## Cài đặt & Chạy nhanh

```bash
git clone https://github.com/257480201061-blam/A3-QuanLyKhoHang.git
cd A3-QuanLyKhoHang
g++ -std=c++11 -Wall -Wextra A3.cpp -o quanlykho
./quanlykho   # Windows: quanlykho.exe
```

> **Lưu ý:** Chỉ cần biên dịch duy nhất tệp `A3.cpp`. Các tệp `.cpp` / `.h` còn lại là module lưu lại từ quá trình chia nhánh làm việc nhóm.

---

## Thành viên thực hiện

| Thành viên | Phụ trách |
| :--- | :--- |
| **Bảo Lâm** | Quản lý repo, lớp `MatHang`, tích hợp bản hoàn chỉnh (`A3.cpp`) |
| **KIM CHI** | Thiết kế lớp `Phieu`, `PhieuFactory` và nhật ký kho |
| **Thu Uyên** | Quản lý kho, lô hàng và phiếu nhập (`a3.2.cpp`) |
| **Tạ Phương Thảo** | Module `PhieuXuat` và `PhieuXuatHuy` |
| **Đào Hương Linh** | Module menu và cảnh báo tồn kho / hết hạn (`menu.cpp`) |
