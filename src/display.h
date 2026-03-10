#ifndef DISPLAY_H
#define DISPLAY_H

#include <GxEPD2_BW.h>
#include <Adafruit_GFX.h>

// 7.5" E-Paper Display (800x480)
extern GxEPD2_BW<GxEPD2_750_GDEY075T7, GxEPD2_750_GDEY075T7::HEIGHT> epaper;

void displayInit();
void displayClear();
void displayUpdate();

// Zeichen-Primitiven
void drawTextLarge(int x, int y, const char* text);    // ~36px
void drawTextMedium(int x, int y, const char* text);   // ~24px
void drawTextSmall(int x, int y, const char* text);    // ~18px
void drawTextXLarge(int x, int y, const char* text);   // ~48px

// Zentriert auf Displaybreite (800px)
void drawTextCenteredLarge(int y, const char* text);
void drawTextCenteredMedium(int y, const char* text);
void drawTextCenteredXLarge(int y, const char* text);

// Layout-Helfer
void drawHLine(int y);
void drawThickHLine(int y);
void drawThickBorder();
void drawInvertedBackground();
void drawFooter3Buttons(const char* left, const char* middle, const char* right);
void drawFooter1Button(const char* middle);

// UI-Elemente
void drawDegreeSymbol(int x, int y);
void drawBullet(int x, int y, int radius = 4);
void drawRoundedBox(int x, int y, int w, int h, bool filled);

#endif
