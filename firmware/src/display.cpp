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

void displayResult(float heightCm, float heightInch, uint32_t flightMs, float bestCm, bool newBest) {
  if (!ok) return;
  oled.clearDisplay();
  oled.setTextSize(3);  // 24 px hoch
  oled.setCursor(0, 0);
  oled.printf("%.1f", heightCm);
  oled.setTextSize(2);
  oled.print(" cm");
  oled.setCursor(0, 28);  // 16 px hoch
  oled.printf("%.1f in", heightInch);
  oled.setTextSize(1);  // 8 px hoch
  oled.setCursor(0, 46);
  if (newBest) {
    oled.printf("%lums  NEUER BEST!", static_cast<unsigned long>(flightMs));
  } else {
    oled.printf("%lums  Best %.1fcm", static_cast<unsigned long>(flightMs), bestCm);
  }
  oled.setCursor(0, 56);
  oled.print("Taste = neuer Sprung");
  oled.display();
}
