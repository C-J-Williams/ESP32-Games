#ifndef GAME_UI_H
#define GAME_UI_H

#include <Arduino.h>

void drawGameHeader(const unsigned short* headerImage);

void drawHeaderText(const char* line1, uint16_t colour1,
                    const char* line2, uint16_t colour2);

void drawScoreBar(unsigned long high, unsigned long score);

void drawGameOverScreen(unsigned long score, unsigned long best);

int selectFromList(const unsigned short* headerImage, const char* title,
                   const char* const names[], int count);

unsigned long loadHighScore(int eepromOffset);
void saveHighScore(int eepromOffset, unsigned long value);

#endif