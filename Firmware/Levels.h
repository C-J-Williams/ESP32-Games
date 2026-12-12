#ifndef LEVELS_H
#define LEVELS_H

#include <Arduino.h>
#include "Globals.h"
#include "TFT.h"

extern uint8_t levelBuffer[GRID_HEIGHT][GRID_WIDTH];

void loadLevelFromPattern(const char* const pattern[GRID_HEIGHT]);

void drawTile(int tileX, int tileY);

void drawLevel();

#endif