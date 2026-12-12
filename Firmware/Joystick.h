#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <Arduino.h>
#include "Globals.h"

inline void initJoystick() {
    pinMode(JOY_X, INPUT);
    pinMode(JOY_Y, INPUT);
}

inline int joyX() {
    return analogRead(JOY_X);
}

inline int joyY() {
    return analogRead(JOY_Y);
}

inline bool joyLeft() {
    return analogRead(JOY_X) < 1200;
}

inline bool joyRight() {
    return analogRead(JOY_X) > 2800;
}

inline bool joyUp() {
    return analogRead(JOY_Y) < 1200;
}

inline bool joyDown() {
    return analogRead(JOY_Y) > 2800;
}

inline void joyDirection(int& dx, int& dy) {
    int jx = joyX();
    int jy = joyY();

    dx = (jx < 1200) ? -1 : (jx > 2800 ? 1 : 0);
    dy = (jy < 1200) ? -1 : (jy > 2800 ? 1 : 0);

    if (dx != 0 && dy != 0) {
        if (abs(jx - 2048) >= abs(jy - 2048))
            dy = 0;
        else
            dx = 0;
    }
}

inline bool joyMovedLeft() {
    static bool last = false;
    bool now = joyLeft();
    bool pressed = (now && !last);
    last = now;
    return pressed;
}

inline bool joyMovedRight() {
    static bool last = false;
    bool now = joyRight();
    bool pressed = (now && !last);
    last = now;
    return pressed;
}

inline bool joyMovedUp() {
    static bool last = false;
    bool now = joyUp();
    bool pressed = (now && !last);
    last = now;
    return pressed;
}

inline bool joyMovedDown() {
    static bool last = false;
    bool now = joyDown();
    bool pressed = (now && !last);
    last = now;
    return pressed;
}

#endif