#pragma once
#include <stdint.h>

bool displayBegin();
// Zwei Textzeilen, z. B. fuer Statusmeldungen
void displayMessage(const char* line1, const char* line2 = nullptr);
// Grosse Hoehenanzeige mit Bestwert und Anzahl Spruenge
void displayJump(float heightCm, uint32_t flightMs, float bestCm, uint16_t count);
