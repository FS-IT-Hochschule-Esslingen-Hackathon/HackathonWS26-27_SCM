// Sprungmesser: Kontaktmatte misst die Flugzeit, daraus folgt die Sprunghoehe.
// h = g * t^2 / 8
#include <Arduino.h>

#include "display.h"
#include "jump_detector.h"
#include "pins.h"

namespace {
// --- Flanken der Matte per Interrupt mit genauem Zeitstempel puffern ---
struct Edge {
  bool contact;
  uint32_t tUs;
};
constexpr uint8_t QUEUE_SIZE = 32;
Edge queue[QUEUE_SIZE];
volatile uint8_t qHead = 0, qTail = 0;
portMUX_TYPE qMux = portMUX_INITIALIZER_UNLOCKED;

void IRAM_ATTR onMatChange() {
  const uint32_t t = micros();
  const bool contact = digitalRead(PIN_MAT) == LOW;
  portENTER_CRITICAL_ISR(&qMux);
  const uint8_t next = (qHead + 1) % QUEUE_SIZE;
  if (next != qTail) {  // bei vollem Puffer verwerfen
    queue[qHead] = {contact, t};
    qHead = next;
  }
  portEXIT_CRITICAL_ISR(&qMux);
}

bool popEdge(Edge& e) {
  bool has = false;
  portENTER_CRITICAL(&qMux);
  if (qTail != qHead) {
    e = queue[qTail];
    qTail = (qTail + 1) % QUEUE_SIZE;
    has = true;
  }
  portEXIT_CRITICAL(&qMux);
  return has;
}

// --- Zustand der Serie ---
JumpDetector detector;
JumpState shownState = JumpState::Landed;  // erzwingt erste Anzeige
float bestCm = 0;
uint16_t count = 0;
bool showingResult = false;

void showState(JumpState s) {
  if (s == shownState) return;
  shownState = s;
  if (showingResult) return;  // Ergebnis stehen lassen, bis erneut gesprungen wird
  switch (s) {
    case JumpState::Empty: displayMessage("Matte", "Auf die Matte stellen"); break;
    case JumpState::Settling: displayMessage("Ruhig", "stehen bleiben..."); break;
    case JumpState::Ready: displayMessage("Bereit!", "Springen!"); break;
    default: break;
  }
}

void resetSeries() {
  bestCm = 0;
  count = 0;
  showingResult = false;
  shownState = JumpState::Landed;
  Serial.println("[serie] zurueckgesetzt");
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(PIN_MAT, INPUT_PULLUP);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  displayBegin();

  // Anfangszustand der Matte melden, dann Flanken per Interrupt
  JumpResult dummy;
  detector.onEdge(digitalRead(PIN_MAT) == LOW, micros(), dummy);
  attachInterrupt(digitalPinToInterrupt(PIN_MAT), onMatChange, CHANGE);

  Serial.println("Sprungmesser bereit. CSV: sprung,nr,flugzeit_ms,hoehe_cm");
}

void loop() {
  Edge e;
  while (popEdge(e)) {
    JumpResult r;
    if (detector.onEdge(e.contact, e.tUs, r)) {
      count++;
      if (r.heightCm > bestCm) bestCm = r.heightCm;
      showingResult = true;
      displayJump(r.heightCm, r.flightUs / 1000, bestCm, count);
      Serial.printf("sprung,%u,%.1f,%.1f\n", count, r.flightUs / 1000.0f, r.heightCm);
    }
    if (detector.state() == JumpState::Airborne) showingResult = false;
  }
  detector.update(micros());
  showState(detector.state());

  // Taster: Serie zuruecksetzen (einfache Entprellung)
  static uint32_t lastPress = 0;
  if (digitalRead(PIN_BUTTON) == LOW && millis() - lastPress > 500) {
    lastPress = millis();
    resetSeries();
  }
}
