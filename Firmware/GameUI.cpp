#include "GameUI.h"
#include "Globals.h"
#include "Buttons.h"
#include "Joystick.h"
#include "TFT.h"
#include <EEPROM.h>

void drawGameHeader(const unsigned short* headerImage)
{
    tft.fillScreen(ST77XX_BLACK);
    tft.drawRGBBitmap(0, 0, headerImage, 160, HEADER_HEIGHT);
}

void drawHeaderText(const char* line1, uint16_t colour1,
                    const char* line2, uint16_t colour2)
{
    tft.fillRect(160, 0, 160, HEADER_HEIGHT, ST77XX_BLACK);
    tft.setTextSize(2);

    tft.setTextColor(colour1);
    tft.setCursor(165, 10);
    tft.print(line1);

    tft.setTextColor(colour2);
    tft.setCursor(165, 28);
    tft.print(line2);
}

void drawScoreBar(unsigned long high, unsigned long score)
{
    char line1[16];
    char line2[16];
    snprintf(line1, sizeof(line1), "High:%lu", high);
    snprintf(line2, sizeof(line2), "Score:%lu", score);

    drawHeaderText(line1, ST77XX_GREEN, line2, ST77XX_WHITE);
}

void drawGameOverScreen(unsigned long score, unsigned long best)
{
    tft.fillRect(0, HEADER_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT - HEADER_HEIGHT, ST77XX_BLACK);

    tft.setTextColor(ST77XX_RED);
    tft.setTextSize(3);
    tft.setCursor(60, HEADER_HEIGHT + 10);
    tft.print("GAME OVER");

    tft.drawLine(40, HEADER_HEIGHT + 40, 280, HEADER_HEIGHT + 40, DARKGREY);

    tft.setTextSize(2);

    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(60, HEADER_HEIGHT + 60);
    tft.print("Score: ");
    tft.print(score);

    tft.setTextColor(ST77XX_GREEN);
    tft.setCursor(60, HEADER_HEIGHT + 90);
    tft.print("Best: ");
    tft.print(best);

    tft.setTextColor(ST77XX_RED);
    tft.setCursor(60, HEADER_HEIGHT + 140);
    tft.print("Press START");
}

int selectFromList(const unsigned short* headerImage, const char* title,
                   const char* const names[], int count)
{
    drawGameHeader(headerImage);

    tft.setTextSize(2);
    tft.setTextColor(ST77XX_GREEN);
    tft.setCursor(170, 10);
    tft.print("Select");
    tft.setCursor(170, 30);
    tft.print(title);

    int selected = 0;
    int lastSelected = -1;
    bool startReleased = false;

    while (true)
    {
        if (selected != lastSelected)
        {
            tft.fillRect(0, HEADER_HEIGHT, SCREEN_WIDTH, SCREEN_HEIGHT - HEADER_HEIGHT, ST77XX_BLACK);

            for (int i = 0; i < count; i++)
            {
                tft.setTextColor(i == selected ? ST77XX_YELLOW : ST77XX_WHITE);
                tft.setCursor(20, HEADER_HEIGHT + 20 + i * 30);
                tft.print(names[i]);
            }

            lastSelected = selected;
        }

        if (buttonPressed(BTN_Y) || joyMovedUp())
            selected = (selected + count - 1) % count;

        if (buttonPressed(BTN_A) || joyMovedDown())
            selected = (selected + 1) % count;

        int startState = digitalRead(BTN_START);
        if (startState == HIGH) startReleased = true;

        if (startState == LOW && startReleased)
        {
            delay(150);
            return selected;
        }

        if (selectLongHold())
            return -1;

        delay(5);
    }
}

unsigned long loadHighScore(int eepromOffset)
{
    unsigned long value = EEPROM.readULong(eepromOffset);
    return (value == 0xFFFFFFFF) ? 0 : value;
}

void saveHighScore(int eepromOffset, unsigned long value)
{
    EEPROM.writeULong(eepromOffset, value);
    EEPROM.commit();
}
