# Nhà thông minh 3 tầng · DIY STEM

Dự án Arduino độc lập dành cho ESP32 DevKit 30 chân trên bo DIY STEM. Sketch chứa sẵn web tiếng Việt, chạy trực tiếp trên ESP32.

Mở bảng điều khiển để xem trạng thái theo từng tầng. Mục **Đấu nối I/O** trên web tra nhanh chân của ESP32 và MCP23017.

- [Tải demo tương tác](SmartHome_3Tang_Dashboard_Preview.html), rồi mở file HTML bằng trình duyệt để thử bằng dữ liệu mô phỏng.
- [Xem ảnh toàn bộ dashboard](SmartHome_3Tang_Dashboard_Preview.png).

## Chạy thử trên bo STEM

1. Mở `SmartHome_3Tang.ino` trong Arduino IDE. Chọn **DOIT ESP32 DEVKIT V1**, dùng Arduino-ESP32 3.x và cài **DHT sensor library** cùng **Adafruit Unified Sensor**.
2. Khi nạp, rút nguồn jack DC và dùng cáp USB dữ liệu. Khi thử bằng nguồn jack DC sau đó, rút USB nếu PCB chưa có mạch cách ly hai nguồn.
3. Mở Serial Monitor ở **115200 baud** và nhấn EN để xem tên Wi-Fi, địa chỉ và mật khẩu. Kết nối điện thoại với **DIY-STEM-Nha3Tang**, mở địa chỉ ESP32 in ra, thường là `http://192.168.4.1`, rồi đăng nhập bằng tên `stem` và mật khẩu trên Serial. Mật khẩu đổi khi ESP32 khởi động lại. Nếu dùng router cho demo, điền Wi-Fi trong `Config.h` và mở địa chỉ LAN in trên Serial.
4. Bản mặc định đọc DHT11, điều khiển ba LED trên PCB và dùng cổng SG90 cho giàn phơi. Thử servo khi tháo tay đòn khỏi cơ cấu, chọn xung phù hợp trong `Config.h` rồi mới lắp lại. Còi dùng GPIO14 khi phát hiện báo động.

## Chân kết nối

| Chức năng | Chân | Cấu hình |
| --- | --- | --- |
| Nhiệt độ, độ ẩm tầng 3 | DHT11 có sẵn, GPIO32 | Mặc định |
| Giàn phơi | SG90 có sẵn, GPIO13 | Mặc định |
| Đèn nhà xe / phòng khách / phòng ngủ | LED đỏ GPIO27 / vàng GPIO26 / xanh GPIO25 | Mặc định |
| Còi chung | GPIO14, có sẵn | Mặc định |
| Mưa | DO → GPIO4 | `USE_RAIN` |
| Chuyển động nhà xe | PIR OUT → GPIO35 | `USE_PIR` |
| Khói / khí bếp | MQ-2 DO → GPIO39 | `USE_GAS` |
| Cửa gara | HC-SR04 TRIG GPIO23, ECHO GPIO36, servo riêng GPIO33 | `USE_GARAGE` |
| Quạt phòng khách, quạt phòng ngủ | MCP23017 GPA0, GPA1 → ngõ vào driver tương thích 3,3 V, kích mức cao | `USE_EXPANDER` |
| Lửa nhà xe | DO → MCP23017 GPA2 | `USE_EXPANDER` và `USE_FLAME` |
| Camera nhà xe | ESP32-CAM riêng, URL ảnh MJPEG trong `CAMERA_URL` | Tùy chọn |

Đấu tất cả thiết bị có dây chung GND. Ngõ vào ESP32 và MCP23017 dùng mức 3,3 V. Hạ mức ECHO 5 V của HC-SR04 và mọi ngõ DO 5 V trước khi nối. Có thể dùng bộ chia 10 kΩ ở phía ECHO và 18 kΩ xuống GND với ECHO kéo đẩy 5 V. Với các ngõ vào GPIO35, GPIO36 và GPIO39, bảo đảm tín hiệu có mức xác định bằng điện trở ngoài hoặc mạch chuyển mức. GPIO4 và GPA2 cũng cần mức xác định theo loại ngõ ra cảm biến. Kiểm tra cực tính DO rồi chỉnh các hằng `*_ACTIVE`.

MCP23017 dùng nguồn 3,3 V, SDA GPIO21 và SCL GPIO22. Nối A0/A1/A2 xuống GND để chọn địa chỉ 0x20, giữ RESET ở mức cao, kéo lên SDA/SCL về 3,3 V nếu bus chưa có điện trở kéo lên. Dùng driver DC phù hợp và điện trở giữ trạng thái tắt trên đầu vào driver khi bật nguồn. Servo dùng nguồn 5 V đủ dòng và chung GND với ESP32. Dùng tải DC điện áp thấp cho mô hình.

## Logic tự động

- **Nhà xe:** PIR giữ đèn sáng 15 giây sau lần cuối phát hiện chuyển động. HC-SR04 mở cửa khi có ba mẫu liên tiếp trong khoảng 2–18 cm. Nút đóng chỉ hoạt động khi có ba mẫu mới liên tiếp từ 25 cm trở lên. Đặt bề mặt nền để cảm biến có echo hợp lệ khi cửa thông thoáng. Khi lắp servo, xác nhận chiều quay và khoảng chạy trước.
- **Phòng khách và bếp:** tín hiệu DO của MQ-2 báo khi vượt ngưỡng trên module, đồng thời kích còi. PIR và MQ-2 có thời gian chờ 60 giây khi khởi động để trình diễn. Với MQ-2, làm nóng và chỉnh ngưỡng theo tài liệu của module. Thiết bị phục vụ mô hình học tập.
- **Giàn phơi:** khi có mưa thì tự thu, khóa lệnh phơi trong lúc mưa và chờ thao tác sau khi khô. Servo báo lệnh gần nhất, vì chưa có công tắc hành trình hoặc phản hồi vị trí.
- **Camera:** đặt ESP32-CAM và thiết bị xem trên cùng mạng, điền URL luồng MJPEG vào cấu hình. Mở mục Camera để bắt đầu xem. Dùng web trên mạng Wi-Fi của mô hình hoặc mạng LAN tin cậy.
