#include "emergency_screen.h"
#include "../display.h"
#include "../icons.h"
#include <Fonts/FreeSansBold24pt7b.h>
#include <Fonts/FreeSansBold18pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>

void drawEmergencyScreen(const AlertData& alert) {
  // Schwarzer Hintergrund — maximale Aufmerksamkeit
  drawInvertedBackground();

  // Grosser Notruf-Text
  drawTextCenteredXLarge(80, "!! NOTRUF !!");

  // 112 riesig
  epaper.setFont(&FreeSansBold24pt7b);
  int16_t x1, y1;
  uint16_t w, h;
  epaper.getTextBounds("112", 0, 0, &x1, &y1, &w, &h);
  // Weisser Kasten hinter 112 fuer Kontrast
  int boxX = 400 - w / 2 - 20;
  epaper.fillRoundRect(boxX, 100, w + 40, 70, 10, GxEPD_WHITE);
  epaper.setTextColor(GxEPD_BLACK);
  epaper.setCursor(400 - w / 2, 155);
  epaper.print("112");
  epaper.setTextColor(GxEPD_WHITE);

  drawTextCenteredLarge(220, "SOFORT ANRUFEN!");

  // Alert-Titel
  drawTextCenteredMedium(280, alert.title);

  // Alert-Beschreibung (eine Zeile)
  if (strlen(alert.body) > 0) {
    char bodyShort[60];
    strncpy(bodyShort, alert.body, 59);
    bodyShort[59] = '\0';
    drawTextCenteredMedium(320, bodyShort);
  }

  drawTextCenteredLarge(390, "BITTE SOFORT 112 WAEHLEN");

  // Weisser Footer-Balken
  epaper.fillRect(0, 420, 800, 60, GxEPD_WHITE);
  epaper.setTextColor(GxEPD_BLACK);
  drawFooter1Button("[ Gesehen ]");
  epaper.setTextColor(GxEPD_WHITE);

  displayUpdate();
}
