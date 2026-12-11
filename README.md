# Sprungmesser – Team SCM

Unser Projekt für den [Embedded AI Hackathon der Fachschaft IT](https://fachschaft-it-hochschule-esslingen.github.io/Events/hackathon/) an der Hochschule Esslingen.

> **Abgabe:** [Präsentation (PPTX, mit Demo-Video)](docs/SCM_Sprungmesser_Praesentation_aktualisiert.pptx) ·
> [Projektdokumentation (PDF, 4 Seiten)](docs/SCM_Sprungmesser_Dokumentation_aktualisiert.pdf) ·
> [Devlog](docs/DEVLOG.md)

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

**Wie hoch springst du wirklich?** Wir spielen selbst Volleyball. Beim Block, Angriff und
Sprungaufschlag zählt die Sprungleistung, und im Training wollen wir sehen, ob wir besser werden,
statt das nur zu schätzen.

Der Sprungmesser misst die Höhe eines Sprungs aus dem Stand. Man stellt sich auf eine selbst
gebaute Kontaktmatte und springt. Die Matte erkennt Absprung und Landung, der Mikrocontroller misst
die Flugzeit *t* und berechnet daraus die Anhebung des Körperschwerpunkts:

    h = g · t² / 8        (Beispiel: 0,50 s Flugzeit → 30,7 cm)

Das Ergebnis steht sofort auf dem OLED, ohne Smartphone, Computer oder Sensor am Körper.
Zielgruppe sind Amateurvereine, Trainer und sportlich Aktive (Volleyball, Basketball,
Athletiktraining, Schulsport). Der Prototyp ist ein Machbarkeitsnachweis für einzelne beidbeinige
Sprünge, kein zertifiziertes Diagnostikgerät.

### Status (11.12.2026)

- Firmware läuft auf dem XIAO ESP32-S3 Sense.
- Kontaktmatte aus zwei Kartonplatten mit Aluminiumkontakten ist gebaut und angeschlossen.
- **Live-Demo:** Ein echter beidbeiniger Sprung auf der fertigen Matte ergab **33,6 cm / 13,2 in**
  („NEUER BEST!“). Das Video ist in der Präsentation eingebettet.
- Kabeltests: 6 von 6 kurzen Trennungen erkannt, Sperre ignorierte 15 Kontaktwechsel, Bestwert korrekt.
- Noch offen: Genauigkeit gegen eine Referenz (240-fps-Video) prüfen, Kamera-Erweiterung.
  Die KI-Komponente ist bisher **nur Entwicklungswerkzeug** (Claude Code), keine Messfunktion.

Verlauf und Entscheidungen: [docs/DEVLOG.md](docs/DEVLOG.md).

## Hardware

Ursprünglich sollte ein MPU-6050 am Gürtel die Flugzeit messen. Die Module waren beim Hackathon
vergeben, deshalb messen wir am Boden mit einer Kontaktmatte. Nebeneffekt: Man muss nichts am
Körper tragen.

| Teil | Anschluss am XIAO ESP32-S3 Sense |
|---|---|
| OLED 0,96" SSD1306, 128×64 (I²C, 0x3C) | VCC → 3V3, GND → GND, SDA → D4, SCL → D5 |
| Kontaktmatte | Kontakt 1 → D0 (GPIO1, interner Pull-up), Kontakt 2 → GND |
| Taster (neue Messung) | D1 (GPIO2) → Taster → GND |
| USB-Netzteil / Powerbank | Stromversorgung im Betrieb (nicht über den Laptop) |

Zum Testen ohne Matte: zwei Kabel an D0 und GND zusammenhalten (= steht auf der Matte),
loslassen (= in der Luft), wieder zusammenhalten (= Landung).

### Kontaktmatte

Die Matte ist ein großer Schalter: Belastet schließen die Kontakte (LOW), entlastet öffnen sie
(HIGH, Pull-up).

- Zwei Kartonplatten, auf den Innenseiten Aluminiumkontakte (gekreuzte Alustreifen bzw.
  Alu-Klebeband), Kontaktseiten zueinander.
- Dazwischen Schaumstoff als Abstandshalter (Entwurf: ca. 1–2 mm), damit sich die Kontakte nur
  beim Draufstehen berühren.
- Je ein Kontakt per Krokodilklemme an D0 bzw. GND.
- Mit dem Multimeter prüfen: Durchgang nur, wenn jemand draufsteht.

Skizze des Schichtaufbaus und Fotos des Prototyps: siehe Präsentation (Folien 4–5) und
Dokumentation (Abb. 1–3).

## Aufbau des Repos

```
firmware/                 PlatformIO-Projekt (VS Code + PlatformIO öffnen)
├── platformio.ini
├── include/pins.h        Pinbelegung
├── lib/jump/             Sprungerkennung + Höhenberechnung (ohne Hardware-Abhängigkeit)
└── src/
    ├── main.cpp          Matte entprellen, Ablauf mit Sperre und Taster, Ergebnis anzeigen
    └── display.*         OLED-Ausgabe
docs/
├── DEVLOG.md             Was wir wann gemacht haben
├── SCM_Sprungmesser_Praesentation_aktualisiert.pptx   Abschlusspräsentation mit Demo-Video
└── SCM_Sprungmesser_Dokumentation_aktualisiert.pdf    Projektdokumentation (4 Seiten)
```

## Bedienung

1. `firmware/` in VS Code mit PlatformIO öffnen, hochladen, Serial Monitor öffnen.
   (PlatformIO nicht aus Git Bash installieren, das scheitert mit „MSys/Mingw is not supported“.)
2. Das OLED zeigt „Bitte auf die Matte stellen“.
3. Auf die Matte stellen und ruhig stehen (300 ms stabiler Kontakt), bis „Bereit!“ erscheint, dann springen.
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

**Entprellung:** Die Kontakte prellen stark (im Test bis zu ca. 60 Wechsel in 10 ms). Ein Interrupt
merkt sich den ersten Wechsel einer Serie, nach 10 ms Ruhe wird der stabile Pegel ausgewertet.
Als Zeitpunkt zählt der erste Wechsel, damit die Wartezeit nicht in die Flugzeit eingeht.

Messregeln für vergleichbare Werte: beidbeinig abspringen und landen, Hände an der Hüfte,
mit gestreckten Beinen landen (gebeugte Knie verlängern die Flugzeit und ergeben zu hohe Werte).

## Markt

Sprunghöhenmessung gibt es schon. Unsere Chance sehen wir nicht im Messprinzip, sondern in einer
sehr günstigen, sofort nutzbaren Stand-alone-Lösung für den Breitensport.

| Angebot | Messprinzip | Preis (Anbieterangabe, 11.12.2026) |
|---|---|---|
| [Chronojump](https://chronojump.org/product/contact-platform-kit-composite/) | Kontaktmatte + Computer | A4 132,84 €, A2 261,72 € (netto) |
| [Just Jump](https://www.performbetter.com/just-jump-system/) | Kontaktmatte + Handgerät | 849,95 US-$ |
| [VERT](https://www.myvert.com/buy-now) | Wearable + App | 249,99 US-$ (Volleyball-Kit) |
| [Powereact Jump Gate](https://powereact.com/de/products/jump-gate) | Infrarot + Display | 249,99 € |
| [My Jump Lab](https://apps.apple.com/de/app/my-jump-lab-my-jump-3/id1554077178) | Smartphone-Video | kostenlos, In-App-Käufe |
| **Team SCM** | Kontaktmatte + OLED | Ziel: geringe Materialkosten, kein Verkaufspreis festgelegt |

Preise sind Momentaufnahmen; ein echter Kostenvorteil ist erst mit Stückliste und robuster Matte belegbar.

## Roadmap

1. **Validieren:** Messreihe gegen Handy-Zeitlupe (240 fps), Wiederholbarkeit, Rutschfestigkeit,
   Haltbarkeit der Matte.
2. **Erweitern:** Kamera des XIAO Sense erkennt einen farbigen Hüftmarker am höchsten Punkt und
   plausibilisiert die Flugzeitmessung (z. B. Landung mit gebeugten Knien → Sprung ungültig).
3. **Markt testen:** Vereine befragen, Materialkosten kalkulieren, Zahlungsbereitschaft ermitteln.

## Quellen

- [Info-Repo der Fachschaft](https://github.com/FS-IT-Hochschule-Esslingen-Hackathon/HackathonEmbedded-AI): `platformio.ini`, Pinbelegung, Dos & Don'ts
- Bibliotheken: Adafruit SSD1306, Adafruit GFX
- Flugzeit-Methode h = g·t²/8 (gleiche Schwerpunkthöhe bei Absprung und Landung):
  [Reliability and validity of the Chronojump open-source jump mat system (2020)](https://pmc.ncbi.nlm.nih.gov/articles/PMC7433325/)
- Sprungtests im Volleyball:
  [Changes in Countermovement Jump Height in Elite Volleyball Players (2024)](https://www.mdpi.com/2076-3417/14/11/4463)
- Selbstbau-Kontaktmatte: [Chronojump: Construction Contact Platform](https://chronojump.org/construction-contact-platform/)
- Marktpreise: siehe Tabelle [Markt](#markt), zuletzt eingesehen am 11.12.2026

KI-Einsatz: Claude Code half bei Ideenfindung, Firmware-Grundgerüst und Doku. Details im
[Devlog](docs/DEVLOG.md).

## Team

Team **SCM**

- [@PianZu](https://github.com/PianZu)
