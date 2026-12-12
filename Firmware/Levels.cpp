#include "Levels.h"
#include "Sprites.h"

uint8_t levelBuffer[GRID_HEIGHT][GRID_WIDTH];

void loadLevelFromPattern(const char* const pattern[GRID_HEIGHT]) {

    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {

            char c = pattern[y][x];

            switch (c) {
                case '#': levelBuffer[y][x] = TILE_BRICK1; break;
                case 'B': levelBuffer[y][x] = TILE_BRICK2; break;
                case 'C': levelBuffer[y][x] = TILE_BRICK3; break;
                case 'D': levelBuffer[y][x] = TILE_BRICK4; break;

                case '1': levelBuffer[y][x] = TILE_BARRIER1; break;
                case '2': levelBuffer[y][x] = TILE_BARRIER2; break;
                case '3': levelBuffer[y][x] = TILE_BARRIER3; break;
                case '4': levelBuffer[y][x] = TILE_BARRIER4; break;

                default:  levelBuffer[y][x] = TILE_EMPTY; break;
            }
        }
    }
}

void drawTile(int tileX, int tileY) {

    int px = tileX * TILE_SIZE;
    int py = HEADER_HEIGHT + tileY * TILE_SIZE;

    switch (levelBuffer[tileY][tileX]) {

        case TILE_BRICK1:   tft.drawRGBBitmap(px, py, bricks1,   TILE_SIZE, TILE_SIZE); break;
        case TILE_BRICK2:   tft.drawRGBBitmap(px, py, bricks2,   TILE_SIZE, TILE_SIZE); break;
        case TILE_BRICK3:   tft.drawRGBBitmap(px, py, bricks3,   TILE_SIZE, TILE_SIZE); break;
        case TILE_BRICK4:   tft.drawRGBBitmap(px, py, bricks4,   TILE_SIZE, TILE_SIZE); break;

        case TILE_BARRIER1: tft.drawRGBBitmap(px, py, barrier1,  TILE_SIZE, TILE_SIZE); break;
        case TILE_BARRIER2: tft.drawRGBBitmap(px, py, barrier2,  TILE_SIZE, TILE_SIZE); break;
        case TILE_BARRIER3: tft.drawRGBBitmap(px, py, barrier3,  TILE_SIZE, TILE_SIZE); break;
        case TILE_BARRIER4: tft.drawRGBBitmap(px, py, barrier4,  TILE_SIZE, TILE_SIZE); break;

        default:
            tft.fillRect(px, py, TILE_SIZE, TILE_SIZE, ST77XX_BLACK);
            break;
    }
}

void drawLevel() {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            drawTile(x, y);
        }
    }
}