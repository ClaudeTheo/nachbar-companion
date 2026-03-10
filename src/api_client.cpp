#include "api_client.h"
#include "config.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>

// HTTPS-Client (Zertifikatsprüfung übersprungen für Prototyp)
static WiFiClientSecure secureClient;
static bool secureClientInit = false;

// HTTP oder HTTPS automatisch erkennen
static void httpBeginAuto(HTTPClient& http, const String& url) {
  if (url.startsWith("https")) {
    if (!secureClientInit) {
      secureClient.setInsecure();
      secureClientInit = true;
    }
    http.begin(secureClient, url);
  } else {
    http.begin(url);
  }
}

static const char* WOCHENTAGE[] = {
  "Sonntag", "Montag", "Dienstag", "Mittwoch",
  "Donnerstag", "Freitag", "Samstag"
};

static const char* MONATE[] = {
  "Januar", "Februar", "Marz", "April", "Mai", "Juni",
  "Juli", "August", "September", "Oktober", "November", "Dezember"
};

bool apiInit() {
  // XIAO ESP32-S3 braucht niedrigere Sicherheitsstufe
  WiFi.mode(WIFI_STA);
  WiFi.setMinSecurity(WIFI_AUTH_WPA_PSK);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.printf("WiFi verbinden mit '%s'", WIFI_SSID);
  int retries = 0;
  while (WiFi.status() != WL_CONNECTED && retries < 60) {
    delay(500);
    Serial.print(".");
    retries++;
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.printf("WiFi fehlgeschlagen! Status: %d\n", WiFi.status());
    return false;
  }

  Serial.print("Verbunden! IP: ");
  Serial.println(WiFi.localIP());

  configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "pool.ntp.org");
  return true;
}

static void getCurrentTime(char* buf, size_t len) {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    strftime(buf, len, "%H:%M", &timeinfo);
  } else {
    strncpy(buf, "--:--", len);
  }
}

static void getCurrentDate(char* buf, size_t len) {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    snprintf(buf, len, "%s, %d. %s %d",
             WOCHENTAGE[timeinfo.tm_wday],
             timeinfo.tm_mday,
             MONATE[timeinfo.tm_mon],
             timeinfo.tm_year + 1900);
  } else {
    strncpy(buf, "Datum nicht verfuegbar", len);
  }
}

int getCurrentHour() {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    return timeinfo.tm_hour;
  }
  return 12;
}

bool apiFetchStatus(StatusData& out) {
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  String url = String(API_BASE_URL) + "/status?token=" + DEVICE_TOKEN;
  httpBeginAuto(http, url);
  http.setTimeout(10000);

  int code = http.GET();
  if (code != 200) {
    Serial.printf("API Fehler: %d\n", code);
    http.end();
    return false;
  }

  String payload = http.getString();
  http.end();

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, payload);
  if (err) {
    Serial.printf("JSON Fehler: %s\n", err.c_str());
    return false;
  }

  out.weatherTemp = doc["weather"]["temp"] | 0;
  strncpy(out.weatherIcon, doc["weather"]["icon"] | "cloud", sizeof(out.weatherIcon));

  getCurrentTime(out.timeStr, sizeof(out.timeStr));
  getCurrentDate(out.dateStr, sizeof(out.dateStr));

  const char* lastCheckin = doc["lastCheckin"] | "";
  out.hasCheckedInToday = (strlen(lastCheckin) > 0);
  if (out.hasCheckedInToday && strlen(lastCheckin) >= 16) {
    out.lastCheckinTime[0] = lastCheckin[11];
    out.lastCheckinTime[1] = lastCheckin[12];
    out.lastCheckinTime[2] = ':';
    out.lastCheckinTime[3] = lastCheckin[14];
    out.lastCheckinTime[4] = lastCheckin[15];
    out.lastCheckinTime[5] = '\0';
  } else {
    strncpy(out.lastCheckinTime, "--:--", sizeof(out.lastCheckinTime));
  }

  JsonObject appt = doc["nextAppointment"];
  if (!appt.isNull()) {
    strncpy(out.nextAppointmentTitle, appt["title"] | "", sizeof(out.nextAppointmentTitle));
    strncpy(out.nextAppointmentDate, appt["date"] | "", sizeof(out.nextAppointmentDate));
  } else {
    out.nextAppointmentTitle[0] = '\0';
    out.nextAppointmentDate[0] = '\0';
  }

  out.unreadCount = doc["unreadCount"] | 0;
  JsonArray alerts = doc["alerts"];
  out.alertCount = 0;
  for (JsonObject a : alerts) {
    if (out.alertCount >= MAX_ALERTS) break;
    AlertData& ad = out.alerts[out.alertCount];
    strncpy(ad.id, a["id"] | "", sizeof(ad.id));
    strncpy(ad.category, a["category"] | "other", sizeof(ad.category));
    strncpy(ad.title, a["title"] | "", sizeof(ad.title));
    strncpy(ad.body, a["body"] | "", sizeof(ad.body));
    ad.isEmergency = a["isEmergency"] | false;
    strncpy(ad.timeAgo, "Gerade eben", sizeof(ad.timeAgo));
    out.alertCount++;
  }

  return true;
}

bool apiSendCheckin(char* checkedInAt, size_t len) {
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  String url = String(API_BASE_URL) + "/checkin";
  httpBeginAuto(http, url);
  http.addHeader("Content-Type", "application/json");

  JsonDocument doc;
  doc["token"] = DEVICE_TOKEN;
  String body;
  serializeJson(doc, body);

  int code = http.POST(body);
  if (code == 200) {
    String resp = http.getString();
    JsonDocument respDoc;
    deserializeJson(respDoc, resp);
    strncpy(checkedInAt, respDoc["checkedInAt"] | "", len);
    http.end();
    return true;
  }

  Serial.printf("Check-in Fehler: %d\n", code);
  http.end();
  return false;
}

bool apiAckAlert(const char* alertId) {
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  String url = String(API_BASE_URL) + "/alert-ack";
  httpBeginAuto(http, url);
  http.addHeader("Content-Type", "application/json");

  JsonDocument doc;
  doc["token"] = DEVICE_TOKEN;
  doc["alertId"] = alertId;
  String body;
  serializeJson(doc, body);

  int code = http.POST(body);
  http.end();
  return code == 200;
}
