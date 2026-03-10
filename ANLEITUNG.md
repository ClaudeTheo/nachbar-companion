# Nachbar.io Companion — Anleitung

## Was ist das?

Ein Senioren-Gerät (reTerminal E1001) mit E-Paper-Display und 3 Tasten.
Es zeigt Wetter, Uhrzeit, Nachrichten und Check-in-Status aus der Nachbar.io App an.
Keine Smartphone-Kenntnisse nötig.

---

## Hardware

- **Gerät:** Seeed reTerminal E1001 (ESP32-S3, 7.5" E-Paper 800x480)
- **Anschluss:** USB-C an PC (COM5)
- **WLAN:** WLAN-TT_2.4

---

## Bedienung

Das Gerät hat 3 Tasten:

| Taste | Position | Funktion |
|-------|----------|----------|
| Links (KEY2) | Links | Zurück / Vorherige Nachricht |
| Mitte (KEY1) | Mitte | Aktion: Check-in / Nachricht als gesehen markieren |
| Rechts (KEY0) | Rechts | Weiter / Nächste Nachricht |

### Bildschirme

1. **Home-Screen:** Wetter, Uhrzeit, Datum, Check-in-Status, Nachrichtenanzahl
2. **Alert-Screen:** Einzelne Nachricht anzeigen (mit Links/Rechts blättern)
3. **Notfall-Screen:** Schwarzer Hintergrund mit "NOTRUF: 112 ANRUFEN!" (wird automatisch bei Notfällen angezeigt)
4. **Check-in-Bestätigung:** Zeigt "ALLES IN ORDNUNG" mit Uhrzeit

---

## Entwickler-Setup

### Voraussetzungen

- Python 3.x installiert
- PlatformIO: `python -m pip install platformio`
- Node.js + npm (für den Dev-Server)

### Projekt-Struktur

```
nachbar-companion/          # Firmware (ESP32)
  src/
    config.h               # WiFi, API-URL, Token, Pins
    main.cpp               # Hauptprogramm
    api_client.cpp/.h      # HTTP-Kommunikation
    display.cpp/.h         # E-Paper-Ansteuerung
    input.cpp/.h           # Tasten-Eingabe
    state.cpp/.h           # Zustandsmaschine
    icons.h                # Wetter-Icons (48x48 Bitmaps)
    screens/               # Bildschirm-Layouts
      home_screen.cpp
      alert_screen.cpp
      emergency_screen.cpp
      checkin_screen.cpp

nachbar-io/                 # Next.js Backend
  app/api/device/
    status/route.ts        # GET: Wetter, Alerts, Check-in-Status
    checkin/route.ts       # POST: Check-in senden
    alert-ack/route.ts     # POST: Alert als gesehen markieren
  lib/device/
    weather.ts             # Open-Meteo Wetter-API
```

### Konfiguration (config.h)

```cpp
// WiFi
#define WIFI_SSID     "WLAN-TT_2.4"
#define WIFI_PASS     "Thomas0815"

// API — Lokal testen oder Produktion
#define API_BASE_URL  "http://192.168.178.60:3000/api/device"  // Lokal
// #define API_BASE_URL  "https://nachbar.io/api/device"       // Produktion

// Device-Token (aus Supabase device_tokens Tabelle)
#define DEVICE_TOKEN  "3fa30af55e89354add5c12ebfcb7a7ed824e8d43fe1cc28cb50f9fc9e8dcc3a0"
```

### Firmware bauen + flashen

```bash
cd nachbar-companion

# Bauen
python -m platformio run

# Flashen (Gerät muss per USB angeschlossen sein)
python -m platformio run --target upload

# Serial Monitor (Debugging)
python -m platformio device monitor --baud 115200
```

**Wichtig:** Der Serial Monitor blockiert den COM-Port. Vor dem Flashen muss er geschlossen werden!

### Dev-Server starten

```bash
cd nachbar-io
npm run dev
```

Server läuft dann auf `http://localhost:3000`. Das Gerät muss die lokale IP (z.B. `192.168.178.60`) in `config.h` eingetragen haben.

### Neuen Device-Token erstellen

```bash
cd nachbar-io
node -e "
const { createClient } = require('@supabase/supabase-js');
const supabase = createClient(
  'https://uylszchlyhbpbmslcnka.supabase.co',
  process.env.SUPABASE_SERVICE_ROLE_KEY
);
(async () => {
  const { data, error } = await supabase
    .from('device_tokens')
    .insert({ household_id: 'HOUSEHOLD_UUID_HIER', device_name: 'Beschreibung' })
    .select('id, token, device_name')
    .single();
  console.log(error || data);
})();
"
```

Den generierten Token dann in `config.h` als `DEVICE_TOKEN` eintragen.

---

## Umstellung auf Produktion

1. In `config.h` die API-URL ändern:
   ```cpp
   #define API_BASE_URL  "https://nachbar.io/api/device"
   ```
2. Firmware neu bauen + flashen
3. Sicherstellen, dass `nachbar.io` auf Vercel deployed ist und die `.env`-Variablen gesetzt sind

---

## Polling-Intervalle

| Zeitraum | Intervall |
|----------|-----------|
| Normal (07-22 Uhr) | 5 Minuten |
| Bei offenen Alerts | 2 Minuten |
| Nacht (22-07 Uhr) | 15 Minuten |

---

## Fehlerbehebung

| Problem | Lösung |
|---------|--------|
| COM5 belegt | Serial Monitor oder anderen Prozess schließen |
| SSL-Fehler | Prüfen ob HTTPS-URL korrekt ist; für HTTP lokale IP verwenden |
| API 500 | `SUPABASE_SERVICE_ROLE_KEY` in `.env.local` prüfen |
| API 401 | Device-Token prüfen (in `config.h` und `device_tokens` Tabelle) |
| Kein WiFi | SSID und Passwort in `config.h` prüfen |
| Display leer | SPI-Pins prüfen (siehe `config.h`, Zeile 30-36) |
