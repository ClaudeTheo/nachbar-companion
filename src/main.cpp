#include <Arduino.h>
#include <WiFi.h>
#include "config.h"
#include "display.h"
#include "input.h"
#include "api_client.h"
#include "state.h"

AppContext appCtx;

void setup() {
  Serial.begin(115200);
  // Warten bis USB CDC bereit (ESP32-S3)
  unsigned long serialStart = millis();
  while (!Serial && millis() - serialStart < 3000) {
    delay(10);
  }
  delay(500);
  Serial.println();
  Serial.println("=== Nachbar.io Companion ===");

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  pinMode(BUZZER_PIN, OUTPUT);

  Serial.println("Display initialisieren...");
  displayInit();
  displayClear();
  drawTextLarge(150, 200, "Nachbar.io");
  drawTextMedium(200, 260, "Verbinde mit WiFi...");
  displayUpdate();

  inputInit();

  if (apiInit()) {
    displayClear();
    drawTextLarge(150, 200, "Nachbar.io");
    drawTextMedium(200, 260, "Verbunden! Lade Daten...");
    displayUpdate();

    if (apiFetchStatus(appCtx.status)) {
      Serial.println("Status geladen.");
      appCtx.lastPoll = millis();
    }
  } else {
    displayClear();
    drawTextLarge(100, 200, "WiFi fehlgeschlagen!");
    drawTextMedium(100, 260, "Bitte Verbindung pruefen.");
    displayUpdate();
  }

  stateInit(appCtx);

  // Startup-Töne
  ledcSetup(0, 800, 8);
  ledcAttachPin(BUZZER_PIN, 0);
  ledcWriteTone(0, 800);
  delay(100);
  ledcWriteTone(0, 1200);
  delay(100);
  ledcWriteTone(0, 0);
  ledcDetachPin(BUZZER_PIN);

  Serial.println("Setup abgeschlossen.");
}

void loop() {
  ButtonEvent event = inputPoll();
  stateUpdate(appCtx, event);

  if (WiFi.status() != WL_CONNECTED) {
    static unsigned long lastReconnect = 0;
    if (millis() - lastReconnect > 30000) {
      Serial.println("WiFi neu verbinden...");
      WiFi.reconnect();
      lastReconnect = millis();
    }
  }

  delay(50);
}
