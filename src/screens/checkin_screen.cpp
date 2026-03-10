#include "checkin_screen.h"
#include "../display.h"
#include "../icons.h"

void drawCheckinScreen(const char* timeStr) {
  displayClear();

  // Grosses Haekchen zentriert
  drawIcon(epaper, 376, 60, ICON_CHECK);

  // Bestaetigung
  drawTextCenteredXLarge(185, "ALLES IN ORDNUNG");

  // Trennlinie
  drawThickHLine(210);

  char confirmStr[50];
  snprintf(confirmStr, sizeof(confirmStr), "Check-in gesendet um %s Uhr", timeStr);
  drawTextCenteredMedium(260, confirmStr);

  drawTextCenteredMedium(310, "Ihre Nachbarn sind informiert.");

  // Hinweis
  drawTextCenteredMedium(380, "Bildschirm wechselt automatisch...");

  displayUpdate();
}
