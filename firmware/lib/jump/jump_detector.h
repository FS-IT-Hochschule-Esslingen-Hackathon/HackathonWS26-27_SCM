#pragma once
#include <stdint.h>

// Erkennt Spruenge auf einer Kontaktmatte und berechnet die Hoehe aus der Flugzeit.
// Reine Logik ohne Arduino-Abhaengigkeit, damit sie auch auf dem PC testbar ist.
//
// Physik: h = g * t^2 / 8   (t = Flugzeit, Absprung und Landung auf gleicher Hoehe)

struct JumpConfig {
  uint32_t readyStableUs = 300000;  // so lange muss man ruhig stehen, bevor gemessen wird
  uint32_t minFlightUs = 100000;    // kuerzere Unterbrechungen = Prellen der Folie (~1 cm)
  uint32_t maxFlightUs = 1115000;   // laengere = von der Matte gestiegen (1,115 s = 152,5 cm = 60 in)
  uint32_t landingLockUs = 300000;  // nach der Landung: Prellen ignorieren
};

struct JumpResult {
  uint32_t flightUs;
  float heightCm;
};

enum class JumpState : uint8_t {
  Empty,     // niemand auf der Matte
  Settling,  // jemand steht drauf, aber noch nicht lange genug
  Ready,     // bereit zum Springen
  Airborne,  // in der Luft
  Landed,    // gerade gelandet, Sperrzeit laeuft
};

class JumpDetector {
 public:
  explicit JumpDetector(const JumpConfig& cfg = JumpConfig()) : cfg_(cfg) {}

  // Jede Aenderung der Matte melden: contact = true heisst Kontakt geschlossen.
  // Liefert true, wenn damit ein gueltiger Sprung beendet wurde (Ergebnis in `out`).
  bool onEdge(bool contact, uint32_t tUs, JumpResult& out);

  // Regelmaessig aufrufen (z. B. in loop), damit Zeitgrenzen greifen.
  void update(uint32_t nowUs);

  JumpState state() const { return state_; }

  static float heightFromFlightCm(uint32_t flightUs);

 private:
  JumpConfig cfg_;
  JumpState state_ = JumpState::Empty;
  bool contact_ = false;
  uint32_t contactSinceUs_ = 0;  // seit wann Kontakt geschlossen
  uint32_t takeoffUs_ = 0;
  uint32_t landedUs_ = 0;
};
