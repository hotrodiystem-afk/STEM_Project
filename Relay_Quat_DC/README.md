# Điều khiển quạt DC bằng rơ-le 5 V

Bài thực hành dùng **BUTTON 1** trên bo DIY STEM để bật hoặc tắt một quạt DC hai dây qua kênh 1 của module rơ-le 4 kênh 5 V. Quạt mặc định tắt khi cấp nguồn.

- [Mã Arduino](Relay_Quat_DC.ino)

## Thử từng bước

1. Nối **GPIO23 qua điện trở 1 kΩ vào B của NPN**, C đến **IN1**, E xuống GND và mắc điện trở **10 kΩ từ B xuống GND**. Giữ jumper **JD-VCC/VCC**, cấp **5 V** vào VCC và nối chung GND nguồn 5 V, module và bo STEM. Để trống các cọc tải khi thử lần đầu.
2. Rút adapter khỏi bo rồi nạp sketch bằng Arduino IDE. Chọn bo **DOIT ESP32 DEVKIT V1** và đúng cổng COM.
3. Rút USB, cấp adapter cho bo và cấp nguồn 5 V cho module. Bấm **BUTTON 1** để nghe rơ-le đóng, rồi bấm lần nữa để kiểm tra rơ-le nhả.
4. Ngắt nguồn. Nối cực dương nguồn quạt đến **COM1**, **NO1** đến dây dương quạt và dây âm quạt về cực âm nguồn quạt. Cấp nguồn lại và dùng nguồn đúng điện áp ghi trên quạt.

Bài này dùng **tải DC điện áp thấp**. GPIO23 được dùng riêng cho bài thực hành này. Trong dự án Nhà thông minh 3 tầng, GPIO23 là chân TRIG của HC-SR04.
