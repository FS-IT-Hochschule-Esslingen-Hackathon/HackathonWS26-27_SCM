#pragma once
#include <stdint.h>

bool displayBegin();
// Zwei Textzeilen, z. B. fuer Statusmeldungen
void displayMessage(const char* line1, const char* line2 = nullptr);
// Ergebnis eines Sprungs: Hoehe in cm (gross) und Zoll, Flugzeit, Bestwert, Hinweis auf den Taster
void displayResult(float heightCm, float heightInch, uint32_t flightMs, float bestCm, bool newBest);
