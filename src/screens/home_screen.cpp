#include "home_screen.h"
#include "../display.h"
#include "../icons.h"

static const unsigned char* weatherIcon(const char* icon) {
  if (strcmp(icon, "sun") == 0) return ICON_SUN;
  return ICON_CLOUD;
}

void drawHomeScreen(const StatusData& data) {
  displayClear();

  // ===== HEADER: Wetter + Uhrzeit (y: 0-65) =====
  drawIcon(epaper, 20, 10, weatherIcon(data.weatherIcon));
  char tempStr[10];
  snprintf(tempStr, sizeof(tempStr), "%d", data.weatherTemp);
  drawTextLarge(75, 48, tempStr);
  // Grad-Symbol nach der Temperaturzahl
  int tempW = (data.weatherTemp >= 10 || data.weatherTemp < 0) ? 42 : 24;
  drawDegreeSymbol(75 + tempW, 48);
  drawTextLarge(75 + tempW + 12, 48, "C");

  // Uhrzeit rechts
  drawTextXLarge(580, 50, data.timeStr);

  drawThickHLine(68);

  // ===== DATUM (y: 80-115) =====
  drawTextCenteredLarge(105, data.dateStr);

  // ===== CHECK-IN BOX (y: 125-190) =====
  if (data.hasCheckedInToday) {
    drawRoundedBox(30, 125, 740, 60, true);
    // Weisses Haekchen-Feld in der schwarzen Box
    epaper.fillRoundRect(38, 131, 48, 48, 5, GxEPD_WHITE);
    drawIcon(epaper, 38, 131, ICON_CHECK);
    // Weisser Text
    epaper.setTextColor(GxEPD_WHITE);
    char checkinStr[60];
    snprintf(checkinStr, sizeof(checkinStr), "Check-in erledigt  -  %s Uhr", data.lastCheckinTime);
    drawTextMedium(100, 165, checkinStr);
    epaper.setTextColor(GxEPD_BLACK);
  } else {
    drawRoundedBox(30, 125, 740, 60, false);
    drawTextMedium(55, 163, "Noch kein Check-in heute");
    drawTextSmall(530, 163, "Mittlere Taste druecken");
  }

  // ===== NACHRICHTEN-BEREICH (y: 200-425) =====
  drawThickHLine(200);

  if (data.alertCount > 0) {
    char msgHeader[50];
    snprintf(msgHeader, sizeof(msgHeader), "%d Nachricht%s im Quartier",
             data.alertCount, data.alertCount == 1 ? "" : "en");
    drawTextLarge(30, 240, msgHeader);

    // Vorschau der Nachrichten (max 3)
    int yPos = 280;
    int maxPreview = (data.alertCount > 3) ? 3 : data.alertCount;

    for (int i = 0; i < maxPreview; i++) {
      const AlertData& a = data.alerts[i];

      // Aufzaehlungspunkt
      drawBullet(42, yPos, 5);

      // Notfall rot markiert (dicker Strich links)
      if (a.isEmergency) {
        epaper.fillRect(30, yPos - 16, 5, 22, GxEPD_BLACK);
      }

      // Titel (gekuerzt auf ~55 Zeichen)
      char title[56];
      strncpy(title, a.title, 55);
      title[55] = '\0';
      drawTextMedium(58, yPos, title);

      yPos += 40;
    }

    if (data.alertCount > 3) {
      char moreStr[30];
      snprintf(moreStr, sizeof(moreStr), "... und %d weitere", data.alertCount - 3);
      drawTextSmall(58, yPos, moreStr);
    }

    // Hinweis auf Navigation
    drawTextSmall(30, 410, "Rechte Taste: Nachrichten lesen");
  } else {
    drawTextCenteredLarge(300, "Keine neuen Nachrichten");
    drawTextCenteredMedium(345, "Alles ruhig im Quartier.");
  }

  // ===== FOOTER =====
  drawFooter3Buttons("< Zurueck", "[ Alles OK ]", "Weiter >");
  displayUpdate();
}
