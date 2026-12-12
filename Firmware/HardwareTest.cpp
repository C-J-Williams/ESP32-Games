#include "HardwareTest.h"
#include "Globals.h"
#include "Buttons.h"
#include "Joystick.h"
#include "TFT.h"

static const char* getButtonPressed() {
    if (buttonDown(BTN_X))      return "X";
    if (buttonDown(BTN_Y))      return "Y";
    if (buttonDown(BTN_A))      return "A";
    if (buttonDown(BTN_B))      return "B";
    if (buttonDown(BTN_START))  return "START";
    if (buttonDown(BTN_SELECT)) return "SELECT";
    return "NONE";
}

static const char* getJoyDirection() {
    int jx = joyX();
    int jy = joyY();

    if (jx < 1500) return "LEFT";
    if (jx > 2500) return "RIGHT";
    if (jy < 1500) return "UP";
    if (jy > 2500) return "DOWN";
    return "CENTER";
}

static void drawHardwareStatic() {
    tft.fillScreen(ST77XX_BLACK);

    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(3);
    tft.setCursor(10, 10);
    tft.print("INPUT TEST");
    tft.setCursor(11, 10);
    tft.print("INPUT TEST");

    tft.setTextSize(2);
    tft.setCursor(10, 50);
    tft.print("Joystick: ");
    tft.setCursor(10, 90);
    tft.print("Button: ");

    drawExitHint();
}

static void drawValue(int y, const char* text) {
    tft.fillRect(150, y, 160, 25, ST77XX_BLACK);
    tft.setTextColor(ST77XX_GREEN);
    tft.setTextSize(2);
    tft.setCursor(150, y);
    tft.print(text);
}

void runHardwareTest() {
    drawHardwareStatic();

    const char* lastJoyDir = nullptr;
    const char* lastBtn = nullptr;

    while (true) {
        const char* joyDir = getJoyDirection();
        const char* btn = getButtonPressed();

        if (joyDir != lastJoyDir) {
            drawValue(50, joyDir);
            lastJoyDir = joyDir;
        }

        if (btn != lastBtn) {
            drawValue(90, btn);
            lastBtn = btn;
        }

        if (selectLongHold())
            return;

        delay(10);
    }
}