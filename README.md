# Sprungmesser – Team SCM

Unser Projekt für den [Embedded AI Hackathon der Fachschaft IT](https://fachschaft-it-hochschule-esslingen.github.io/Events/hackathon/) an der Hochschule Esslingen.

## Eckdaten

| | |
|---|---|
| **Start** | Fr 04.12.2026, 18:00 (open end), Räume F1.-208 / F1.-110 |
| **Kick-off-Pitch** | 19–20 Uhr |
| **Zwischen-Pitch** | 23–24 Uhr |
| **Werkelwoche** | eine Woche, Hardware ausleihbar |
| **Abgabe** | Fr 11.12.2026 |
| **Team** | 2–3 Personen |

## Projekt: Sprungmesser

Misst, wie hoch man aus dem Stand springt. Man stellt sich auf eine Kontaktmatte und springt.
Die Matte erkennt Absprung und Landung auf unter 1 ms genau, aus der Flugzeit *t* folgt die
Höhe des Körperschwerpunkts:

    h = g · t² / 8        (Beispiel: 0,5 s Flugzeit → ca. 31 cm)

Geplant für die Werkelwoche: Die Kamera des XIAO Sense misst zusätzlich die Hüfthöhe am
höchsten Punkt (farbiger Marker). Weichen beide Messungen ab, z. B. weil mit gebeugten Knien
gelandet wurde, wird der Sprung als ungültig markiert.

Status: Firmware für Matte und Anzeige, noch nicht auf Hardware getestet. Verlauf in [docs/DEVLOG.md](docs/DEVLOG.md).

## Hardware

| Teil | Anschluss am XIAO ESP32-S3 Sense |
|---|---|
| OLED 0,96" SSD1306 (I²C, 0x3C) | VCC → 3V3, GND → GND, SDA → D4, SCL → D5 |
| Kontaktmatte | Folie 1 → D0, Folie 2 → GND |
| Taster (Serie zurücksetzen) | D1 → Taster → GND |

Zum Testen ohne Matte: zwei Kabel an D0 und GND zusammenhalten (= steht auf der Matte),
loslassen (= in der Luft), wieder zusammenhalten (= Landung).

Im Betrieb über ein USB-Netzteil oder eine Powerbank versorgen, nicht über den Laptop.

### Kontaktmatte bauen

Zwei Kartonplatten (ca. 60×60 cm) jeweils mit Alu-Klebeband bekleben, Folienseiten zueinander.
Dazwischen dünner Schaumstoff mit Löchern, damit sich die Folien nur beim Draufstehen berühren.
Je eine Folie per Krokodilklemme an D0 bzw. GND. Mit dem Multimeter prüfen: Durchgang nur,
wenn jemand draufsteht.

## Aufbau des Repos

```
firmware/                 PlatformIO-Projekt (VS Code + PlatformIO öffnen)
├── platformio.ini
├── include/pins.h        Pinbelegung
├── lib/jump/             Sprungerkennung + Höhenberechnung (ohne Hardware-Abhängigkeit)
└── src/
    ├── main.cpp          Matte per Interrupt auslesen, Ergebnisse anzeigen
    └── display.*         OLED-Ausgabe
docs/DEVLOG.md            Was wir wann gemacht haben
```

## Bedienung

1. `firmware/` in VS Code mit PlatformIO öffnen, hochladen, Serial Monitor öffnen.
2. Auf die Matte stellen, ruhig stehen, bis „Bereit!“ erscheint, dann springen.
3. Das OLED zeigt Höhe, Flugzeit, Bestwert und Anzahl der Sprünge.
4. Der Serial Monitor gibt jeden Sprung als CSV aus: `sprung,nr,flugzeit_ms,hoehe_cm`.
5. Taster setzt die Serie zurück.

Messregeln für vergleichbare Werte: beidbeinig abspringen und landen, Hände an der Hüfte,
mit gestreckten Beinen landen (gebeugte Knie verlängern die Flugzeit und ergeben zu hohe Werte).

## Quellen

- [Info-Repo der Fachschaft](https://github.com/FS-IT-Hochschule-Esslingen-Hackathon/HackathonEmbedded-AI): `platformio.ini`, Pinbelegung, Dos & Don'ts
- Bibliotheken: Adafruit SSD1306, Adafruit GFX
- Flugzeit-Methode: h = g·t²/8 aus den Wurfgesetzen (gleiche Höhe bei Absprung und Landung)

## Team

Team **SCM**

- [@PianZu](https://github.com/PianZu)
