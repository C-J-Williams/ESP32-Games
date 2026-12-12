#ifndef TFT_H
#define TFT_H

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "Globals.h"

#define DARKGREY 0x7BEF

extern Adafruit_ST7789 tft;

inline void initTFT() {
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);   // backlight on doesn't work well on low

    SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);

    tft.init(SCREEN_HEIGHT, SCREEN_WIDTH);
    tft.setRotation(1);
    tft.fillScreen(ST77XX_BLACK);
}

inline void drawExitHint(const char* text = "Hold SELECT to Exit")
{
    tft.drawFastHLine(20, 215, 280, ST77XX_GREEN);

    tft.setTextColor(ST77XX_YELLOW);
    tft.setTextSize(2);
    tft.setCursor((SCREEN_WIDTH - (int)strlen(text) * 12) / 2, 225);
    tft.print(text);
}

#endif