#ifndef GLOBALS_H
#define GLOBALS_H

#define BTN_X       27   // Left
#define BTN_Y       32   // Up
#define BTN_A       33   // Down
#define BTN_B       19   // Right
#define BTN_START   13   // Start / Confirm
#define BTN_SELECT  15   // Exit / Back

#define JOY_X       34
#define JOY_Y       35

#define I2S_BCLK  26
#define I2S_LRCLK 25
#define I2S_DOUT  22

#define TFT_CS      5
#define TFT_DC      2
#define TFT_RST     4
#define TFT_SCLK    18
#define TFT_MOSI    23
#define TFT_BL      21

#define SCREEN_WIDTH    320
#define SCREEN_HEIGHT   240

#define TILE_SIZE       16
#define HEADER_HEIGHT   48

#define GRID_WIDTH      20
#define GRID_HEIGHT     12

#define TILE_EMPTY      0

#define TILE_BRICK1     1
#define TILE_BRICK2     2
#define TILE_BRICK3     3
#define TILE_BRICK4     4

#define TILE_BARRIER1   5
#define TILE_BARRIER2   6
#define TILE_BARRIER3   7
#define TILE_BARRIER4   8

#define EEPROM_SIZE             64
#define EEPROM_SNAKE_HIGHSCORE  0
#define EEPROM_PONG_HIGHSCORE   4 
#define EEPROM_VOLUME           8

extern int volumePercent;

#endif