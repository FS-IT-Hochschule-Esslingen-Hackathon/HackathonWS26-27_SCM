#pragma once
#include <stdint.h>

// Pinbelegung Sprungmesser auf dem XIAO ESP32-S3 Sense.
// Quelle: Info-Repo BoardDocs/XIAO-ESP32-S3 und XIAO-ESP32-S3-Sense.

// Kontaktmatte: eine Folie an D0, die andere an GND (interner Pull-up).
// LOW = Kontakt geschlossen = jemand steht auf der Matte.
constexpr int PIN_MAT = 1;       // D0 = GPIO1

// Taster gegen GND: Serie zuruecksetzen. D1 = GPIO2, kein Strapping-Pin.
constexpr int PIN_BUTTON = 2;    // D1 = GPIO2

// OLED SSD1306 (I2C, 3,3 V)
constexpr int PIN_I2C_SDA = 5;   // D4
constexpr int PIN_I2C_SCL = 6;   // D5
constexpr uint8_t OLED_ADDR = 0x3C;
