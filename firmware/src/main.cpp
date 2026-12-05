// Sprungmesser: Kontaktmatte misst die Flugzeit, daraus folgt die Sprunghoehe.
// h = g * t^2 / 8
//
// Ablauf:
//   0. Start / Taster: "Bitte auf die Matte stellen"
//   1. Auf die Matte stellen, ruhig stehen -> "Bereit!"
//   2. Springen -> Ergebnis in cm und Zoll bleibt stehen
//   3. Gesperrt: weitere Spruenge zaehlen nicht, bis der Taster gedrueckt wird -> 0.
// Der Bestwert bleibt ueber Taster-Resets erhalten und wird erst beim Ausschalten geloescht.
#include <Arduino.h>

#include "display.h"
#include "jump_detector.h"
#include "pins.h"

namespace {
// --- Matte entprellen ---
// Kontakte prellen: beim Beruehren/Trennen gibt es viele Wechsel innerhalb weniger ms
// (gemessen: bis ca. 60 Wechsel in 10 ms). Der Interrupt merkt sich nur den ERSTEN
// Wechsel einer Serie (= genauer Zeitpunkt von Absprung/Landung) und den letzten.
// Ist die Leitung DEBOUNCE_US lang ruhig, wertet loop() den neuen Pegel aus.
constexpr uint32_t DEBOUNCE_US = 10000;
constexpr float CM_PER_INCH = 2.54f;

volatile bool burstActive = false;
volatile uint32_t burstStartUs = 0;
volatile uint32_t lastEdgeUs = 0;
portMUX_TYPE matMux = portMUX_INITIALIZER_UNLOCKED;
bool stableContact = false;  // zuletzt entprellter Zustand

void IRAM_ATTR onMatChange() {
  const uint32_t t = micros();
  portENTER_CRITICAL_ISR(&matMux);
  if (!burstActive) {
    burstActive = true;
    burstStartUs = t;
  }
  lastEdgeUs = t;
  portEXIT_CRITICAL_ISR(&matMux);
}

// Liefert true, wenn sich der entprellte Zustand geaendert hat.
// `tUs` = Zeitpunkt des ersten Wechsels der Prell-Serie.
bool pollMat(bool& contact, uint32_t& tUs) {
  portENTER_CRITICAL(&matMux);
  const bool active = burstActive;
  const uint32_t start = burstStartUs;
  const uint32_t last = lastEdgeUs;
  const bool quiet = active && (micros() - last >= DEBOUNCE_US);
  if (quiet) burstActive = false;
  portEXIT_CRITICAL(&matMux);
  if (!quiet) return false;

  const bool now = digitalRead(PIN_MAT) == LOW;
  if (now == stableContact) return false;  // nur geprellt, Zustand unveraendert
  stableContact = now;
  contact = now;
  tUs = start;
  return true;
}

// --- Ablauf ---
JumpDetector detector;
JumpState shownState = JumpState::Landed;  // erzwingt erste Anzeige
bool locked = false;  // true = Ergebnis wird angezeigt, Messung gesperrt bis Taster
float bestCm = 0;     // Bestwert seit dem Einschalten, bleibt beim Taster-Reset erhalten

const char* stateName(JumpState s) {
  switch (s) {
    case JumpState::Empty: return "leer";
    case JumpState::Settling: return "ruhig stehen";
    case JumpState::Ready: return "bereit";
    case JumpState::Airborne: return "in der Luft";
    case JumpState::Landed: return "gelandet";
  }
  return "?";
}

void showState(JumpState s) {
  if (s == shownState) return;
  const JumpState prev = shownState;
  shownState = s;
  Serial.printf("[status] %s\n", stateName(s));
  if (prev == JumpState::Airborne && s == JumpState::Empty) {
    Serial.println("[sprung] verworfen: ueber 60 in (1,115 s) in der Luft (abgestiegen?)");
    displayMessage("Zu lange", "Kein Sprung (> 60 in)");
    return;
  }
  switch (s) {
    case JumpState::Empty: displayMessage("Matte", "Bitte auf die Matte stellen"); break;
    case JumpState::Settling: displayMessage("Ruhig", "stehen bleiben..."); break;
    case JumpState::Ready: displayMessage("Bereit!", "Springen!"); break;
    default: break;
  }
}

// Zustand 0: Messung neu starten, mit dem aktuellen Zustand der Matte
void resetAll() {
  locked = false;
  detector = JumpDetector();
  JumpResult dummy;
  detector.onEdge(stableContact, micros(), dummy);
  shownState = JumpState::Landed;  // erzwingt neue Anzeige
  Serial.println("[reset] Zustand 0");
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(1000);
  pinMode(PIN_MAT, INPUT_PULLUP);
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  displayBegin();

  stableContact = digitalRead(PIN_MAT) == LOW;
  attachInterrupt(digitalPinToInterrupt(PIN_MAT), onMatChange, CHANGE);
  resetAll();

  Serial.println("Sprungmesser bereit. CSV: sprung,flugzeit_ms,hoehe_cm,hoehe_inch,best_cm");
}

void loop() {
  // Matte immer entprellen, damit der Zustand nach dem Entsperren stimmt
  bool contact;
  uint32_t tUs;
  if (pollMat(contact, tUs)) {
    Serial.printf("[matte] %s (t=%lu ms)%s\n", contact ? "Kontakt" : "offen",
                  static_cast<unsigned long>(tUs / 1000), locked ? " [gesperrt]" : "");
    JumpResult r;
    if (!locked && detector.onEdge(contact, tUs, r)) {
      locked = true;
      const float inch = r.heightCm / CM_PER_INCH;
      const bool newBest = r.heightCm > bestCm;
      if (newBest) bestCm = r.heightCm;
      displayResult(r.heightCm, inch, r.flightUs / 1000, bestCm, newBest);
      Serial.printf("sprung,%.1f,%.1f,%.1f,%.1f\n", r.flightUs / 1000.0f, r.heightCm, inch, bestCm);
      Serial.println("[status] gesperrt, Taster druecken fuer neuen Sprung");
    }
  }
  if (!locked) {
    detector.update(micros());
    showState(detector.state());
  }

  // Taster: Reset auf Zustand 0. Nur beim Druecken ausloesen (Flanke HIGH -> LOW).
  static bool lastBtn = HIGH;
  static uint32_t lastChange = 0;
  const bool btn = digitalRead(PIN_BUTTON);
  if (btn != lastBtn && millis() - lastChange > 50) {  // 50 ms Entprellung
    lastChange = millis();
    lastBtn = btn;
    if (btn == LOW) {
      Serial.println("[taster] gedrueckt");
      resetAll();
    }
  }
}
