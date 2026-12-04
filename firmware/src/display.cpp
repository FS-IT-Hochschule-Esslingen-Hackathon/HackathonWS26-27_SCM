#include "display.h"

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#include "pins.h"

namespace {
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
bool ok = false;
}  // namespace

bool displayBegin() {
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  ok = oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  if (!ok) {
    Serial.println("[oled] nicht gefunden (Verkabelung, Adresse 0x3C?)");
    return false;
  }
  oled.setTextColor(SSD1306_WHITE);
  return true;
}

void displayMessage(const char* line1, const char* line2) {
  if (!ok) return;
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(0, 8);
  oled.println(line1);
  if (line2) {
    oled.setTextSize(1);
    oled.setCursor(0, 44);
    oled.println(line2);
  }
  oled.display();
}

void displayJump(float heightCm, uint32_t flightMs, float bestCm, uint16_t count) {
  if (!ok) return;
  oled.clearDisplay();
  oled.setTextSize(3);
  oled.setCursor(0, 4);
  oled.printf("%.1f", heightCm);
  oled.setTextSize(2);
  oled.print(" cm");
  oled.setTextSize(1);
  oled.setCursor(0, 36);
  oled.printf("Flug %lu ms", static_cast<unsigned long>(flightMs));
  oled.setCursor(0, 50);
  oled.printf("Best %.1f cm  #%u", bestCm, count);
  oled.display();
}
