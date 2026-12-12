#ifndef BUTTONS_H
#define BUTTONS_H

#include <Arduino.h>
#include "Globals.h"

// Buttons are active-LOW.

inline void initButtons() {
    pinMode(BTN_X,      INPUT);
    pinMode(BTN_Y,      INPUT);
    pinMode(BTN_A,      INPUT);
    pinMode(BTN_B,      INPUT);
    pinMode(BTN_START,  INPUT);
    pinMode(BTN_SELECT, INPUT);
}

inline bool buttonDown(int pin) {
    return digitalRead(pin) == LOW;
}

inline bool buttonPressed(int pin) {
    static uint32_t lastPress[40] = {0};
    uint32_t now = millis();

    if (digitalRead(pin) == LOW) {
        if (now - lastPress[pin] > 200) {
            lastPress[pin] = now;
            return true;
        }
    }

    return false;
}

inline bool selectLongHold() {
    static uint32_t pressStart = 0;
    static bool fired = false;

    if (digitalRead(BTN_SELECT) == LOW) {
        if (pressStart == 0)
            pressStart = millis();

        if (!fired && millis() - pressStart > 800) {
            fired = true;
            return true;
        }
    } else {
        pressStart = 0;
        fired = false;
    }

    return false;
}

inline bool waitForStart() {
    bool released = false;

    while (true) {
        int startState = digitalRead(BTN_START);
        if (startState == HIGH) released = true;

        if (startState == LOW && released) {
            delay(150);
            return true;
        }

        if (selectLongHold())
            return false;

        delay(5);
    }
}

#endif