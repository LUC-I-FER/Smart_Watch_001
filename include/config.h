#ifndef CONFIG_H
#define CONFIG_H

// display configurations
#define DISPLAY_WIDTH 240
#define DISPLAY_HEIGHT 240
#define DISPLAY_CS   5
#define DISPLAY_DC   2
#define DISPLAY_RST  4

// MPU6050 Configuration
#define MPU6050_ADDR 0x68
#define SDA_PIN 21
#define SCL_PIN 22

// WiFi Configuration
#define WIFI_SSID "19_20 2.4G"
#define WIFI_PASS "VMKBConnect"

// Time Configuration
#define NTP_SERVER "pool.ntp.org"
#define GMT_OFFSET 3600
#define DAYLIGHT_OFFSET 3600
#endif