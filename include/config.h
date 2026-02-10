#pragma once
#include <Arduino.h>

/* ========= WIFI ========= */
#define STA_SSID "MyHomeWiFi"
#define STA_PASS "password123"

#define AP_SSID "OTTO_CONTROL"
#define AP_PASS "12345678"

#define WIFI_TIMEOUT 10000

/* ========= I2C ========= */
#define I2C_SDA 8
#define I2C_SCL 9
#define PCA_ADDR 0x70

/* ========= SERVO ========= */
static const uint8_t SERVO_PINS[4] = {4, 5, 6, 7};

/* ========= DFPLAYER ========= */
#define DF_RX 11
#define DF_TX 10