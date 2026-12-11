# Devlog Sprungmesser

Hier halten wir fest, was wir wann gemacht und entschieden haben, was nicht
funktioniert hat und wobei uns KI-Werkzeuge geholfen haben. Die Jury bewertet,
wie wir das Projekt erarbeitet haben, also lieber zu viel als zu wenig notieren.

Format pro Eintrag: Datum/Uhrzeit, wer, was, warum, Ergebnis.

## 04.12.2026

- **Ideenfindung mit KI (Claude Code):** Verworfen wurden u. a. ein KI-Bauteil-Scanner
  („Lab-Buddy“), ein LoRa-Wald-Wächter und eine NFC-Kaffeekasse. Entschieden haben wir
  uns für den Sprungmesser: interaktive Demo, Ergebnis messbar in cm.
- **MPU-6050 → Kontaktmatte:** Ursprünglich sollte ein Beschleunigungssensor am Gürtel
  die Flugzeit messen. Die MPU-6050 waren aber vergeben. Stattdessen Kontaktmatte aus
  Alufolie: eindeutiger Absprung-/Landezeitpunkt, nichts am Körper zu tragen.
- **Kamera nur als Ergänzung:** Die Board-Kamera schafft nur ca. 20–30 Bilder/s, also
  ca. 4–6 cm Fehler bei reiner Zeitmessung. Am höchsten Punkt bewegt sich die Hüfte aber
  kaum, deshalb soll die Kamera dort die Höhe direkt messen und die Matte gegenprüfen.
- **Firmware-Grundgerüst** (erstellt mit Claude Code, von uns zu prüfen):
  Matte per Interrupt mit Zeitstempel in µs, Sprungerkennung mit Entprellung
  (Unterbrechungen < 100 ms = Prellen, > 1 s = abgestiegen), OLED-Anzeige, CSV-Ausgabe.
- **Build-Problem:** PlatformIO-Erstinstallation aus Git Bash scheitert
  („MSys/Mingw is not supported“). In VS Code bzw. PowerShell bauen.

- **Erster Hardware-Test (ca. 22 Uhr)** mit zwei Kabeln statt Matte, Mitschnitt über den
  Serial Monitor:
  - Taster setzte die Serie ständig zurück → Taster löst jetzt nur noch einmal pro Druck aus
    (Flanke statt Pegel).
  - Diagnose-Ausgaben eingebaut (`[matte]`, `[status]`, `[taster]`). Ergebnis: Die Kabel
    **prellen stark**, bis zu ca. 60 Wechsel innerhalb von 10 ms. Der Puffer mit 32 Einträgen
    hätte dabei Wechsel verlieren können.
  - Lösung: Entprellung mit 10 ms Ruhezeit. Als Zeitpunkt zählt der **erste** Wechsel einer
    Prell-Serie, dadurch bleibt die Flugzeit genau.
  - Danach: 6 von 6 kurzen Trennungen als Sprung erkannt, z. B. 440,9 ms → 23,8 cm
    (nachgerechnet: 9,81 · 0,4409² / 8 = 0,238 m). Trennungen über 1 s werden korrekt verworfen.

- **Neuer Ablauf (Wunsch des Teams):** Nach jedem Sprung bleibt das Ergebnis stehen und die
  Messung ist gesperrt, bis der Taster gedrückt wird. So kann niemand versehentlich das
  Ergebnis überschreiben. Anzeige zusätzlich in inch, Bestwert bleibt über Resets erhalten.
  Getestet: 9 Sprünge, Sperre ignorierte 15 Kontaktwechsel, Bestwert korrekt.
- **Obergrenze auf 60 inch** angehoben: maximale Flugzeit 1,115 s statt 1 s
  (t = √(8h/g) mit h = 1,524 m).

## 05.–10.12.2026 (Werkelwoche)

- **Kontaktmatte gebaut:** zwei Kartonplatten mit Aluminiumkontakten auf den Innenseiten,
  Schaumstoff als Abstandshalter (Entwurf: gekreuzte Alustreifen, ca. 1–2 mm Abstand),
  Anschluss per Krokodilklemmen an D0/GND. Aufbau auf Breadboard mit OLED, Taster und XIAO.
- **Praxistest auf der fertigen Matte** (Video): beidbeiniger Sprung, Anzeige
  **33,6 cm / 13,2 in** und „NEUER BEST!“. Belegt die Funktion, noch nicht die Genauigkeit.

## 11.12.2026 (Abgabe)

- **Marktrecherche:** Chronojump, Just Jump, VERT, Powereact Jump Gate und My Jump Lab
  verglichen (Preise am 11.12.2026). Ergebnis: Das Messprinzip ist nicht neu, unsere Chance ist
  eine günstige Stand-alone-Lösung für den Breitensport.
- **Präsentation** (`SCM_Sprungmesser_Praesentation_aktualisiert.pptx`, 12 Folien mit
  Demo-Video) und **Projektdokumentation** (`SCM_Sprungmesser_Dokumentation_aktualisiert.pdf`,
  4 Seiten) erstellt und nach `docs/` hochgeladen.
- README an Präsentation und Doku angepasst (Motivation, Status, Markt, Roadmap, Quellen).

## Offene Punkte

- [x] Auf Hardware testen (zwei Kabel als Matten-Ersatz)
- [x] Kontaktmatte bauen
- [ ] Matte mit Multimeter prüfen und Innenaufbau dokumentieren
- [ ] Messreihe gegen Handy-Zeitlupe (240 fps): Abweichung in cm notieren
- [ ] Wiederholbarkeit, Rutschfestigkeit und Haltbarkeit der Matte prüfen
- [ ] Maximale Flugzeit auch direkt beim Landeereignis prüfen (bisher nur im laufenden
      Zustand `Airborne`, siehe `jump_detector.cpp`)
- [ ] Kamera: farbigen Marker erkennen, Hüfthöhe messen
- [ ] Vereine befragen, Stückliste und Materialkosten kalkulieren
