File chạy chính là A3.cpp, bật ISO C++11 trên Dev-C++ 5.11 
Chú thích các file rời kia là module đóng góp ban đầu của từng bạn không phải là bài nộp hoàn chỉnh tuyệt đối!
Hướng dẫn biên dịch và chạy
1. Yêu cầu môi trường
Mã nguồn dùng C++11. Có thể biên dịch bằng GCC hỗ trợ C++11 hoặc cấu hình Dev-C++ 5.11 để sử dụng chuẩn C++11. 
2. Biên dịch bằng GCC
g++ -std=c++11 -Wall -Wextra -pedantic QuanLyKho_DonGian_DevCpp511.cpp -o QuanLyKho
3. Chạy chương trình
./QuanLyKho
4. Biên dịch bằng Dev-C++ 5.11
1. Mở Dev-C++ 5.11 và chọn File → Open để mở file QuanLyKho_DonGian_DevCpp511.cpp.
2. Mở Tools → Compiler Options → Settings → Code Generation.
3. Tại Language standard (-std), chọn ISO C++11 nếu trình biên dịch có lựa chọn này.
4. Lưu cấu hình, chọn Execute → Compile & Run hoặc nhấn F11.
5. Nếu xuất hiện lỗi, đọc thông báo đầu tiên trong Compile Log; không chỉ sửa dòng bị tô đỏ cuối cùng vì lỗi trước có thể gây lỗi dây chuyền.
5. Cách sử dụng:
1-Thêm mặt hàng: nhập mã, tên, mức tồn tối thiểu và loại hàng.
2-Lập phiếu nhập: nhập mã phiếu, mã hàng, số lượng, ngày; nhập HSD theo loại hàng.
3-Lập phiếu xuất bán: nhập thông tin phiếu và khách hàng.
4-Lập phiếu xuất hủy: nhập thông tin phiếu và lý do hủy.
5-Xem tồn kho theo từng mặt hàng và lô.
6-Cảnh báo mặt hàng có tồn nhỏ hơn mức tối thiểu.
7-Nhập N để cảnh báo lô sắp hết hạn trong N ngày.
8-Xem nhật ký các phiếu đã xử lý thành công.
0-Thoát chương trình.
