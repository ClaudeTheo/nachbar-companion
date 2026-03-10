#include "alert_screen.h"
#include "../display.h"
#include "../icons.h"

// Deutsche Kategorie-Bezeichnungen
static const char* categoryLabel(const char* cat) {
  if (strcmp(cat, "shopping") == 0) return "EINKAUFSHILFE";
  if (strcmp(cat, "tech_help") == 0) return "TECHNIKHILFE";
  if (strcmp(cat, "pet") == 0) return "TIER";
  if (strcmp(cat, "crime") == 0) return "SICHERHEIT";
  if (strcmp(cat, "fire") == 0) return "FEUER";
  if (strcmp(cat, "medical") == 0) return "MEDIZINISCH";
  if (strcmp(cat, "noise") == 0) return "LAERM";
  return "NACHRICHT";
}

void drawAlertScreen(const AlertData& alert, int current, int total) {
  displayClear();

  // ===== HEADER-BAR mit Kategorie =====
  // Schwarze Leiste oben
  epaper.fillRect(0, 0, 800, 50, GxEPD_BLACK);
  epaper.setTextColor(GxEPD_WHITE);
  // Kategorie-Label links
  drawTextMedium(20, 35, categoryLabel(alert.category));
  // Zaehler rechts
  if (total > 1) {
    char countStr[20];
    snprintf(countStr, sizeof(countStr), "%d / %d", current + 1, total);
    drawTextMedium(700, 35, countStr);
  }
  epaper.setTextColor(GxEPD_BLACK);

  // ===== WARNUNG-ICON + TITEL =====
  drawIcon(epaper, 30, 70, ICON_WARNING);

  // Titel gross (neben dem Icon)
  drawTextLarge(90, 105, alert.title);

  // Trennlinie
  drawThickHLine(130);

  // ===== BESCHREIBUNG =====
  // Textumbruch: max ~45 Zeichen pro Zeile, max 4 Zeilen
  const char* text = alert.body;
  int textLen = strlen(text);
  int yPos = 175;
  int lineStart = 0;

  for (int line = 0; line < 5 && lineStart < textLen; line++) {
    int lineEnd = lineStart + 48;
    if (lineEnd >= textLen) {
      lineEnd = textLen;
    } else {
      // Am Wortende umbrechen
      while (lineEnd > lineStart && text[lineEnd] != ' ') {
        lineEnd--;
      }
      if (lineEnd == lineStart) lineEnd = lineStart + 48;
    }

    char lineStr[60];
    int len = lineEnd - lineStart;
    if (len > 59) len = 59;
    strncpy(lineStr, text + lineStart, len);
    lineStr[len] = '\0';
    drawTextMedium(40, yPos, lineStr);
    yPos += 32;

    lineStart = lineEnd;
    if (lineStart < textLen && text[lineStart] == ' ') lineStart++;
  }

  // ===== ZEITANGABE =====
  drawTextSmall(40, 380, alert.timeAgo);

  // ===== FOOTER =====
  if (total > 1) {
    drawFooter3Buttons("< Vorige", "[ Gesehen ]", "Naechste >");
  } else {
    drawFooter3Buttons("< Zurueck", "[ Gesehen ]", "Zurueck >");
  }

  displayUpdate();
}
