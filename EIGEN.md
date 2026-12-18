# Zweig `eigen` – eigene Tasmota-Fassungen

Dieser Zweig ist das offizielle Tasmota (Tag `v16.1.0`) plus wenige eigene Änderungen.
Ohne die eigenen Umgebungen baut er genau wie das Original.

## Änderungen gegenüber Tasmota

| Datei | Änderung | Grund |
|---|---|---|
| `tasmota/tasmota_xsns_sensor/xsns_08_htu21.ino` | Erkennung von HTU21/SI70xx wiederholt bis zu 10× im Abstand von 50 ms | Manche SI7021-Module antworten ca. 170 ms nach dem Start noch nicht auf I²C und werden sonst bis zum nächsten Neustart nicht gefunden |
| `tasmota/my_user_config.h` | bindet `user_config_eigen.h` ein, wenn `-DUSE_CONFIG_EIGEN` gesetzt ist | Bauvarianten ohne die (von Git ignorierte) `user_config_override.h` |
| `tasmota/user_config_eigen.h` | Schalter `EIGEN_SML`, `EIGEN_1M` | Scripter + SML für IR-Leseköpfe; Platz sparen auf 1-MB-Geräten |
| `platformio.ini` | lädt zusätzlich `platformio_tasmota_eigen.ini` | eigene Umgebungen |
| `platformio_tasmota_eigen.ini` | Umgebungen unten | |

## Umgebungen

| Umgebung | Chip / Flash | Inhalt | Für |
|---|---|---|---|
| `tasmota-sensors-4M` | ESP8266, 4 MB | Sensor-Fassung mit SI7021-Korrektur | D1 Mini, NodeMCU mit I²C-/1-Wire-Sensoren |
| `tasmota-sml` | ESP8266, 1 MB | Scripter + SML, Skript im Flash-Sektor (8 KB), ohne Lampen-/Dimmer-Treiber | Sonoff Basic o. ä. mit IR-Lesekopf |
| `tasmota-sml-4M` | ESP8266, 4 MB | Scripter + SML, Skript im Dateisystem, Diagramme | D1 Mini / Sonoff mit 4 MB und IR-Lesekopf |
| `tasmota32-sml` | ESP32 | Scripter + SML, Diagramme, große Arrays | ESP32 mit IR-Lesekopf |

Alle SML-Fassungen: **keine Rules** (Tasmota erlaubt nur Rules oder Scripter),
keine verschlüsselten Zähler (`NO_USE_SML_DECRYPT`), OTA-Adresse leer
(ein versehentliches Update holt also nicht die offizielle Fassung ohne SML).

## Bauen

```bash
git clone -b eigen https://github.com/desiue/Tasmota.git
cd Tasmota
pio run -e tasmota-sml-4M          # oder eine andere Umgebung
```

Ergebnis: `build_output/firmware/<umgebung>.bin` (ESP8266 zusätzlich `.bin.gz` für Web-Update).
Ohne systemweites PlatformIO: `~/.platformio/penv/bin/pio`.

Auf GitHub baut der Workflow *Eigene Fassungen bauen* (`.github/workflows/eigen-build.yml`)
alle vier Umgebungen bei jedem Push auf `eigen` und legt die Dateien als Artefakt ab.

## Flashen

- **Läuft schon Tasmota:** Weboberfläche → *Firmware Upgrade* → Datei hochladen
  (ESP8266: `.bin.gz`; bei 1 MB vorher `tasmota-minimal.bin.gz` aufspielen, wenn der Platz nicht reicht).
- **Neu / per Kabel:** `esptool.py write_flash 0x0 <umgebung>.bin` (ESP8266) bzw.
  `<umgebung>.factory.bin` ab `0x0` (ESP32).
- Wechsel Rules → Scripter: Rules gehen dabei verloren; vorher sichern.
- Wechsel von einer Fassung mit Skript im Flash-Sektor auf eine mit Dateisystem (oder umgekehrt):
  Skript vorher sichern und danach neu einfügen.

## Aktualisieren auf eine neue Tasmota-Fassung

```bash
git remote add upstream https://github.com/arendst/Tasmota.git   # einmalig
git fetch upstream --tags
git rebase --onto v16.2.0 v16.1.0 eigen    # neuen Tag einsetzen
pio run -e tasmota-sml-4M                  # alle Umgebungen probebauen
git push --force-with-lease origin eigen
```

Konflikte entstehen höchstens in den drei geänderten Original-Dateien
(`xsns_08_htu21.ino`, `my_user_config.h`, `platformio.ini`). Ist die SI7021-Korrektur
im Original angekommen, fällt der Commit beim Rebase weg.

## Was nicht hierher gehört

Keine Passwörter, IP-Adressen, Geräte-Einstellungen oder Zählerskripte – die
liegen in der Gerätesicherung bzw. im eigenen Wiki.
