# Điều khiển quạt DC bằng rơ-le 5 V

Dùng **BUTTON 1** trên bo DIY STEM để bật hoặc tắt quạt DC hai dây qua **kênh 1 (K1)** của module rơ-le 4 kênh 5 V. Mỗi lần nhấn nút đổi trạng thái một lần. Chương trình đặt K1 ở trạng thái nhả khi khởi tạo.

## 1. Đấu bo STEM với module rơ-le

Ngắt nguồn và tháo jumper **JD-VCC/VCC** trên module trước khi đấu. Cách đấu này dùng module có ngõ **IN1 kích mức LOW với nguồn logic 3,3 V**.

| Chân trên bo STEM | Chân trên module rơ-le |
| --- | --- |
| GPIO23 | IN1 |
| 3V3 | VCC |
| 5V | JD-VCC |
| GND | GND |

Bo STEM cấp từ adapter **5 V DC đủ dòng** qua jack **DC POWER**. Giữ các cọc vít K1 trống ở lần thử đầu.

## 2. Nạp code và thử rơ-le

1. Tải [Relay_Quat_DC.ino](Relay_Quat_DC.ino), lưu trong thư mục `Relay_Quat_DC` rồi mở bằng Arduino IDE. Với sơ đồ trên, giữ `RELAY_ACTIVE_LOW = true`.
2. Rút adapter của bo và tắt nguồn quạt. Cắm cáp USB dữ liệu. Trong Arduino IDE, chọn **DOIT ESP32 DEVKIT V1**, chọn đúng cổng COM rồi bấm **Upload**. Nếu thiếu tên bo, cài gói **esp32 by Espressif Systems** trong Boards Manager.
3. Rút USB rồi cắm lại adapter. Bấm **BUTTON 1** một lần để K1 đóng và bấm lần nữa để K1 nhả. Chỉ gắn quạt sau khi K1 đóng và nhả đúng.

## 3. Gắn quạt

Ngắt nguồn bo và nguồn quạt rồi đấu cực dương nguồn quạt vào **COM1**, đầu dương của quạt vào **NO1**, đầu âm của quạt về cực âm nguồn quạt. Để trống **NC1**. Dùng quạt DC điện áp thấp và chọn nguồn theo điện áp ghi trên tem quạt.

## Nếu dùng sơ đồ qua transistor NPN

Đổi `RELAY_ACTIVE_LOW` thành `false` trước khi nạp. Theo sơ đồ NPN, nối GPIO23 qua điện trở **1 kΩ** đến B, C đến IN1, E xuống GND và mắc điện trở **10 kΩ** từ B xuống GND. Giữ jumper **JD-VCC/VCC**, cấp **5 V** vào VCC và nối chung GND của bo với module. Phần đấu quạt ở K1 theo bước 3.

GPIO23 trong bài này dùng cho rơ-le. Trong dự án [Nhà thông minh 3 tầng](../SmartHome_3Tang/), chân đó dùng cho TRIG của HC-SR04.
