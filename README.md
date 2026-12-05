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

Status: Firmware läuft auf dem XIAO ESP32-S3 Sense, getestet mit zwei Kabeln als Matten-Ersatz. Verlauf in [docs/DEVLOG.md](docs/DEVLOG.md).

## Hardware

| Teil | Anschluss am XIAO ESP32-S3 Sense |
|---|---|
| OLED 0,96" SSD1306 (I²C, 0x3C) | VCC → 3V3, GND → GND, SDA → D4, SCL → D5 |
| Kontaktmatte | Folie 1 → D0, Folie 2 → GND |
| Taster (neuer Sprung) | D1 → Taster → GND |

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
    ├── main.cpp          Matte entprellen, Ablauf mit Sperre und Taster, Ergebnis anzeigen
    └── display.*         OLED-Ausgabe
docs/DEVLOG.md            Was wir wann gemacht haben
```

## Bedienung

1. `firmware/` in VS Code mit PlatformIO öffnen, hochladen, Serial Monitor öffnen.
2. Das OLED zeigt „Bitte auf die Matte stellen“.
3. Auf die Matte stellen und ruhig stehen, bis „Bereit!“ erscheint, dann springen.
4. Das OLED zeigt das Ergebnis in **cm und inch**, die Flugzeit und den Bestwert
   (bzw. „NEUER BEST!“).
5. Danach ist die Messung **gesperrt**: Weitere Sprünge zählen nicht, bis jemand den
   **Taster** drückt. Der Taster startet wieder bei Schritt 2.
6. Der **Bestwert** bleibt über Taster-Resets erhalten und wird erst beim Ausschalten gelöscht.

Der Serial Monitor gibt jeden Sprung als CSV aus: `sprung,flugzeit_ms,hoehe_cm,hoehe_inch,best_cm`.

| Grenze | Flugzeit | Höhe | Bedeutung |
|---|---|---|---|
| Minimum | 100 ms | ca. 1,2 cm / 0,5 in | kürzere Unterbrechungen = Prellen der Folie |
| Maximum | 1,115 s | ca. 152,5 cm / 60 in | länger = von der Matte gestiegen, „Zu lange“ |

Messregeln für vergleichbare Werte: beidbeinig abspringen und landen, Hände an der Hüfte,
mit gestreckten Beinen landen (gebeugte Knie verlängern die Flugzeit und ergeben zu hohe Werte).

## Quellen

- [Info-Repo der Fachschaft](https://github.com/FS-IT-Hochschule-Esslingen-Hackathon/HackathonEmbedded-AI): `platformio.ini`, Pinbelegung, Dos & Don'ts
- Bibliotheken: Adafruit SSD1306, Adafruit GFX
- Flugzeit-Methode: h = g·t²/8 aus den Wurfgesetzen (gleiche Höhe bei Absprung und Landung)

## Team

Team **SCM**

- [@PianZu](https://github.com/PianZu)
