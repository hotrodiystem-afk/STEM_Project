#pragma once

// Để thử riêng bo STEM, giữ false. Bật từng mục sau khi đấu dây và thử tín hiệu.
constexpr bool USE_RAIN = false;
constexpr bool USE_PIR = false;
constexpr bool USE_GAS = false;
constexpr bool USE_GARAGE = false;   // HC-SR04 và servo cửa riêng
constexpr bool USE_EXPANDER = false; // MCP23017, hai quạt và đầu vào lửa
constexpr bool USE_FLAME = false;    // Cần USE_EXPANDER

constexpr int RAIN_ACTIVE = LOW;
constexpr int GAS_ACTIVE = LOW;
constexpr int FLAME_ACTIVE = LOW;

constexpr int LAUNDRY_OUT_US = 1000;
constexpr int LAUNDRY_IN_US = 2000;
constexpr int GARAGE_CLOSED_US = 1000;
constexpr int GARAGE_OPEN_US = 2000;
constexpr float GARAGE_OPEN_CM = 18;
constexpr float GARAGE_CLEAR_CM = 25;

// Để trống để ESP32 phát Wi-Fi riêng. Mật khẩu hiện trên Serial 115200 mỗi lần bật.
constexpr char WIFI_SSID[] = "";
constexpr char WIFI_PASSWORD[] = "";
// Tùy chọn: URL luồng MJPEG của camera, cùng mạng với thiết bị mở web.
constexpr char CAMERA_URL[] = "";
