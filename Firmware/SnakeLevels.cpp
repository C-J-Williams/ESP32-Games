#include "SnakeLevels.h"

/* 20 x 12 tiles.  # B C D = bricks 1-4,  1-4 = barriers 1-4,  anything else = empty
To add a level: write the pattern below here and add its name
to snakeLevelList / snakeLevelNames on this tab.*/

static const char* const snake_level1[GRID_HEIGHT] = {
    "1BBBBBBBBB22BBBBBBB1",
    "B..................B",
    "B..................B",
    "B..................B",
    "B..................2",
    "B..................2",
    "B..................B",
    "2..................B",
    "2..................B",
    "B..................B",
    "B..................B",
    "1BBBBBB22BB###BBBBB1"
};

static const char* const snake_level2[GRID_HEIGHT] = {
    "CDCDCDCDCDCDCDCDCDCD",
    "D....2.............C",
    "2...........111....2",
    "2...........111....2",
    "C..................C",
    "D..................D",
    "C............2.....C",
    "D............2.....D",
    "C..................C",
    "D..2...............2",
    "C..2...............2",
    "DCDCDCDCDCDCDCDCDCDC"
};

const char* const* const snakeLevelList[] = {
    snake_level1,
    snake_level2
};

const char* const snakeLevelNames[] = {
    "Level 1",
    "Level 2"
};

const int snakeLevelCount = sizeof(snakeLevelList) / sizeof(snakeLevelList[0]);