#include "display.h"
#include "config.h"
#include <SPI.h>

#include <Fonts/FreeSansBold24pt7b.h>
#include <Fonts/FreeSansBold18pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSans9pt7b.h>

SPIClass hspi(HSPI);

GxEPD2_BW<GxEPD2_750_GDEY075T7, GxEPD2_750_GDEY075T7::HEIGHT>
    epaper(GxEPD2_750_GDEY075T7(EPD_CS, EPD_DC, EPD_RST, EPD_BUSY));

void displayInit() {
  hspi.begin(EPD_SCK, -1, EPD_MOSI, EPD_CS);
  epaper.epd2.selectSPI(hspi, SPISettings(2000000, MSBFIRST, SPI_MODE0));
  epaper.init(115200, true, 50, false);
  epaper.setRotation(0);
  epaper.setTextColor(GxEPD_BLACK);
  epaper.setFullWindow();
}

void displayClear() {
  epaper.fillScreen(GxEPD_WHITE);
}

void displayUpdate() {
  epaper.display();
}

// --- Textfunktionen ---

void drawTextXLarge(int x, int y, const char* text) {
  epaper.setFont(&FreeSansBold24pt7b);
  epaper.setCursor(x, y);
  epaper.print(text);
}

void drawTextLarge(int x, int y, const char* text) {
  epaper.setFont(&FreeSansBold18pt7b);
  epaper.setCursor(x, y);
  epaper.print(text);
}

void drawTextMedium(int x, int y, const char* text) {
  epaper.setFont(&FreeSansBold12pt7b);
  epaper.setCursor(x, y);
  epaper.print(text);
}

void drawTextSmall(int x, int y, const char* text) {
  epaper.setFont(&FreeSans9pt7b);
  epaper.setCursor(x, y);
  epaper.print(text);
}

// Zentrierte Textausgabe
static int getTextWidth(const GFXfont* font, const char* text) {
  int16_t x1, y1;
  uint16_t w, h;
  epaper.setFont(font);
  epaper.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  return w;
}

void drawTextCenteredXLarge(int y, const char* text) {
  int w = getTextWidth(&FreeSansBold24pt7b, text);
  drawTextXLarge(400 - w / 2, y, text);
}

void drawTextCenteredLarge(int y, const char* text) {
  int w = getTextWidth(&FreeSansBold18pt7b, text);
  drawTextLarge(400 - w / 2, y, text);
}

void drawTextCenteredMedium(int y, const char* text) {
  int w = getTextWidth(&FreeSansBold12pt7b, text);
  drawTextMedium(400 - w / 2, y, text);
}

// --- Layout-Helfer ---

void drawHLine(int y) {
  for (int x = 20; x < 780; x += 8) {
    epaper.drawFastHLine(x, y, 4, GxEPD_BLACK);
  }
}

void drawThickHLine(int y) {
  epaper.drawFastHLine(20, y, 760, GxEPD_BLACK);
  epaper.drawFastHLine(20, y + 1, 760, GxEPD_BLACK);
}

void drawThickBorder() {
  for (int i = 0; i < 6; i++) {
    epaper.drawRect(i, i, 800 - 2 * i, 480 - 2 * i, GxEPD_BLACK);
  }
}

void drawInvertedBackground() {
  epaper.fillScreen(GxEPD_BLACK);
  epaper.setTextColor(GxEPD_WHITE);
}

void drawFooter3Buttons(const char* left, const char* middle, const char* right) {
  int y = 462;
  epaper.drawFastHLine(0, y - 27, 800, GxEPD_BLACK);
  epaper.drawFastHLine(0, y - 26, 800, GxEPD_BLACK);

  drawTextSmall(25, y, left);

  int16_t x1, y1;
  uint16_t w, h;
  epaper.setFont(&FreeSans9pt7b);
  epaper.getTextBounds(middle, 0, 0, &x1, &y1, &w, &h);
  drawTextSmall(400 - w / 2, y, middle);

  epaper.getTextBounds(right, 0, 0, &x1, &y1, &w, &h);
  drawTextSmall(775 - w, y, right);
}

void drawFooter1Button(const char* middle) {
  int y = 462;
  epaper.drawFastHLine(0, y - 27, 800, GxEPD_BLACK);
  epaper.drawFastHLine(0, y - 26, 800, GxEPD_BLACK);

  int16_t x1, y1;
  uint16_t w, h;
  epaper.setFont(&FreeSans9pt7b);
  epaper.getTextBounds(middle, 0, 0, &x1, &y1, &w, &h);
  drawTextSmall(400 - w / 2, y, middle);
}

// --- UI-Elemente ---

// Grad-Symbol (kleiner Kreis) — FreeSans hat kein Unicode-Gradzeichen
void drawDegreeSymbol(int x, int y) {
  epaper.drawCircle(x + 3, y - 20, 4, GxEPD_BLACK);
  epaper.drawCircle(x + 3, y - 20, 3, GxEPD_BLACK);
}

// Aufzaehlungspunkt
void drawBullet(int x, int y, int radius) {
  epaper.fillCircle(x, y - 4, radius, GxEPD_BLACK);
}

// Abgerundete Box
void drawRoundedBox(int x, int y, int w, int h, bool filled) {
  if (filled) {
    epaper.fillRoundRect(x, y, w, h, 8, GxEPD_BLACK);
  } else {
    epaper.drawRoundRect(x, y, w, h, 8, GxEPD_BLACK);
    epaper.drawRoundRect(x + 1, y + 1, w - 2, h - 2, 7, GxEPD_BLACK);
  }
}
