#include "Menu.h"
#include "Globals.h"
#include "Buttons.h"
#include "Joystick.h"
#include "TFT.h"
#include "Sprites.h"
#include "Audio.h"

#define BOX_X        135
#define BOX_Y        10
#define BOX_W        175
#define BOX_H        220

#define TEXT_X       145
#define TEXT_Y       30
#define LINE_HEIGHT  35

enum MenuState {
    MENU_MAIN,
    MENU_SYSTEM
};

struct MenuItem {
    const char* name;
    int choice;          // value returned by runMenu(); -1 = open System menu
};

static const MenuItem mainMenu[] = {
    { "Snake",   MENU_SNAKE   },
    { "Pong",    MENU_PONG    },
    { "Noughts", MENU_NOUGHTS },
    { "System",  -1           }
};

static const MenuItem systemMenu[] = {
    { "Volume",        MENU_VOLUME      },
    { "Sprite Test",   MENU_SPRITE_TEST },
    { "Audio Test",    MENU_AUDIO_TEST  },
    { "Hardware Test", MENU_HW_TEST     },
    { "OTA Menu",      MENU_OTA         }
};

static MenuState currentMenu = MENU_MAIN;
static int menuIndex = 0;
static bool splashShown = false;

static const MenuItem* currentItems(int& count)
{
    if (currentMenu == MENU_MAIN) {
        count = sizeof(mainMenu) / sizeof(mainMenu[0]);
        return mainMenu;
    }

    count = sizeof(systemMenu) / sizeof(systemMenu[0]);
    return systemMenu;
}

static void drawMenu()
{
    tft.fillRect(BOX_X, BOX_Y, BOX_W, BOX_H, ST77XX_BLACK);
    tft.setTextSize(2);

    int count;
    const MenuItem* items = currentItems(count);

    for (int i = 0; i < count; i++) {
        int y = TEXT_Y + i * LINE_HEIGHT;

        if (i == menuIndex) {
            tft.fillRoundRect(TEXT_X - 5, y - 4, 164, 28, 4, ST77XX_GREEN);
            tft.setTextColor(ST77XX_BLACK);
        } else {
            tft.setTextColor(ST77XX_WHITE);
        }

        tft.setCursor(TEXT_X, y);
        tft.print(items[i].name);
    }
}

int runMenu()
{
    stopAudio();   // nothing carries over from the previous screen

    tft.drawRGBBitmap(0, 0, games_title, SCREEN_WIDTH, SCREEN_HEIGHT);

    if (!splashShown) {
        splashShown = true;
        delay(1000);   // first boot: show the title image on its own
    }

    drawMenu();

    while (true) {
        int count;
        const MenuItem* items = currentItems(count);

        if (buttonPressed(BTN_Y) || joyMovedUp()) {
            menuIndex = (menuIndex + count - 1) % count;
            drawMenu();
        }

        if (buttonPressed(BTN_A) || joyMovedDown()) {
            menuIndex = (menuIndex + 1) % count;
            drawMenu();
        }

        if (buttonPressed(BTN_START)) {
            int choice = items[menuIndex].choice;

            if (choice >= 0)
                return choice;

            currentMenu = MENU_SYSTEM;   // "System"
            menuIndex = 0;
            drawMenu();
        }

        if (buttonPressed(BTN_SELECT) && currentMenu == MENU_SYSTEM) {
            currentMenu = MENU_MAIN;
            menuIndex = 0;
            drawMenu();
        }

        delay(10);
    }
}
