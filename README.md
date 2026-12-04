# CO3009-BTL — Hệ thống đèn giao thông hai tuyến

Bài tập lớn môn Vi xử lý – Vi điều khiển (CO3009). Project chạy trên
XNUCLEO-F103RB và hỗ trợ chế độ tự động, bằng tay, chỉnh thời gian
đèn và hiển thị nhiệt độ, độ ẩm trên LCD.

## Build và nạp chương trình

1. Trên GitHub, chọn **Code → Download ZIP** rồi giải nén.
2. Trong STM32CubeIDE, chọn **File → Open Projects from File System**.
3. Chọn thư mục vừa giải nén có chứa `.project`, rồi bấm **Finish**.
4. Chọn project `Code_BTL` và chạy **Project → Build Project**.
5. Kết nối mạch với máy tính qua cổng USB ST-LINK. Trong CubeIDE, chọn **Debug As → STM32 C/C++ Application** để nạp.
6. Nếu debugger dừng ở đầu `main()`, nhấn **F8 (Resume)** để chạy.
