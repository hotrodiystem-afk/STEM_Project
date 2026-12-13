# Bộ STEM ESP32

Bộ thực hành trên ESP32 DevKit 30 chân với bốn nút nhấn, biến trở, ba LED, còi, OLED, servo SG90 và cảm biến DHT11.

- [Hướng dẫn sử dụng 2 trang](Huong_dan_su_dung_bo_STEM_ESP32.pdf) gồm cách sử dụng, sơ đồ khối và sơ đồ GPIO.
- [Card hướng dẫn nhanh một mặt](Card_huong_dan_nhanh_STEM_ESP32.pdf) để in kèm sản phẩm.
- [Mã nguồn Arduino](ESP32_PCB_Buttons/ESP32_PCB_Buttons.ino) dành cho PCB trong tài liệu.

## Nạp bằng Arduino IDE

1. Lưu sketch trong thư mục `ESP32_PCB_Buttons` và mở file `ESP32_PCB_Buttons.ino`.
2. Cài gói `esp32 by Espressif Systems` và các thư viện `U8g2`, `DHT sensor library` của Adafruit, `Adafruit Unified Sensor`.
3. Rút nguồn DC, cắm cáp USB truyền dữ liệu, chọn **DOIT ESP32 DEVKIT V1** và đúng cổng, rồi bấm **Upload**.

Bản này đã được biên dịch với Arduino-ESP32 3.3.8, U8g2 2.36.19, DHT sensor library 1.4.7 và Adafruit Unified Sensor 1.1.15.
