#include "VolumeMenu.h"
#include "Globals.h"
#include "Buttons.h"
#include "TFT.h"
#include <EEPROM.h>

void loadVolume()
{
    uint8_t saved = EEPROM.readByte(EEPROM_VOLUME);

    if (saved <= 100 && saved % 25 == 0)
        volumePercent = saved;
    else
        volumePercent = 100;
}

static void drawVolumeScreen()
{
    tft.fillScreen(ST77XX_BLACK);

    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(3);
    tft.setCursor(95, 20);
    tft.print("VOLUME");
    tft.setCursor(96, 20);
    tft.print("VOLUME");

    tft.setTextSize(2);
    tft.setCursor(115, 60);
    tft.print(volumePercent);
    tft.print("%");

    tft.drawRoundRect(35, 100, 240, 24, 4, ST77XX_WHITE);
    tft.fillRoundRect(37, 102, map(volumePercent, 0, 100, 0, 236), 20, 4, ST77XX_GREEN);

    tft.setCursor(35, 180);
    tft.print("X <");
    tft.setCursor(125, 180);
    tft.print("Volume");
    tft.setCursor(255, 180);
    tft.print("> B");

    drawExitHint("Press SELECT to Exit");
}

void runVolumeMenu()
{
    drawVolumeScreen();

    int startVolume = volumePercent;

    while (true)
    {
        if (buttonPressed(BTN_B) && volumePercent < 100)
        {
            volumePercent += 25;
            drawVolumeScreen();
        }

        if (buttonPressed(BTN_X) && volumePercent > 0)
        {
            volumePercent -= 25;
            drawVolumeScreen();
        }

        if (buttonPressed(BTN_SELECT))
        {
            if (volumePercent != startVolume)
            {
                EEPROM.writeByte(EEPROM_VOLUME, (uint8_t)volumePercent);
                EEPROM.commit();
            }
            return;
        }

        delay(10);
    }
}