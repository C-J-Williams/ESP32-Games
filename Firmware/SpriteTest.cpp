#include "SpriteTest.h"
#include "Globals.h"
#include "Buttons.h"
#include "TFT.h"
#include "Sprites.h"

void runSpriteTest() {
    tft.fillScreen(ST77XX_BLACK);

    // Row 1: snake parts
    const unsigned short* const snakeParts[] = {
        head_up, head_down, head_left, head_right,
        tail_up, tail_down, tail_left, tail_right, body
    };
    for (int i = 0; i < 9; i++)
        tft.drawRGBBitmap(10 + i * 20, 10, snakeParts[i], 16, 16);

    // Row 2: bricks and barriers
    const unsigned short* const tiles[] = {
        bricks1, bricks2, bricks3, bricks4,
        barrier1, barrier2, barrier3, barrier4
    };
    for (int i = 0; i < 8; i++)
        tft.drawRGBBitmap(10 + i * 20, 30, tiles[i], 16, 16);

    // Row 3: food
    const unsigned short* const foods[] = {
        food1, food2, food3, food4, food5, food6, food7, food8
    };
    for (int i = 0; i < 8; i++)
        tft.drawRGBBitmap(10 + i * 20, 50, foods[i], 16, 16);

    tft.drawRGBBitmap(270, 10, ball, 16, 16);

    tft.drawRGBBitmap(200, 60,  x, 66, 66);
    tft.drawRGBBitmap(200, 140, o, 66, 66);

    drawExitHint();

    waitForStart();   // START or SELECT long hold both exit
}