#ifndef MENU_H
#define MENU_H

enum MenuChoice {
    MENU_SNAKE,
    MENU_PONG,
    MENU_NOUGHTS,
    MENU_VOLUME,
    MENU_SPRITE_TEST,
    MENU_AUDIO_TEST,
    MENU_HW_TEST,
    MENU_OTA
};

int runMenu();

#endif