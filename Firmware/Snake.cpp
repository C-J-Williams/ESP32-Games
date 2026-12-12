#include "Snake.h"
#include "Globals.h"
#include "Buttons.h"
#include "Joystick.h"
#include "TFT.h"
#include "Levels.h"
#include "SnakeLevels.h"
#include "GameUI.h"
#include "Sprites.h"
#include "Audio.h"
#include "AudioAssets.h"

#define MAX_SNAKE     100
#define MOVE_MS       200

struct Segment {
    int x;
    int y;
};

static Segment snake[MAX_SNAKE];
static int snakeLength = 3;

static int dx = 1;
static int dy = 0;

static int foodX = -1;
static int foodY = -1;
static int foodSprite = 1;

static unsigned long score = 0;
static unsigned long highScore = 0;
static unsigned long savedHighScore = 0;

static const unsigned short* const foodSprites[8] = {
    food1, food2, food3, food4, food5, food6, food7, food8
};

static void drawSprite(int tx, int ty, const unsigned short* sprite)
{
    tft.drawRGBBitmap(tx * TILE_SIZE, HEADER_HEIGHT + ty * TILE_SIZE, sprite, TILE_SIZE, TILE_SIZE);
}

static void resetSnake()
{
    snakeLength = 3;
    score = 0;

    snake[0] = {10, 6};
    snake[1] = {9, 6};
    snake[2] = {8, 6};

    dx = 1;
    dy = 0;
}

static void saveIfNewRecord()
{
    if (highScore > savedHighScore)
    {
        saveHighScore(EEPROM_SNAKE_HIGHSCORE, highScore);
        savedHighScore = highScore;
    }
}

// Drawing
static void drawHead()
{
    const unsigned short* sprite;

    if (dx == 1)       sprite = head_right;
    else if (dx == -1) sprite = head_left;
    else if (dy == 1)  sprite = head_down;
    else               sprite = head_up;

    drawSprite(snake[0].x, snake[0].y, sprite);
}

static void drawTail()
{
    const Segment& tail = snake[snakeLength - 1];
    const Segment& prev = snake[snakeLength - 2];
    const unsigned short* sprite;

    if (prev.x > tail.x)      sprite = tail_left;
    else if (prev.x < tail.x) sprite = tail_right;
    else if (prev.y > tail.y) sprite = tail_up;
    else                      sprite = tail_down;

    drawSprite(tail.x, tail.y, sprite);
}

static void drawWholeSnake()
{
    for (int i = 1; i < snakeLength - 1; i++)
        drawSprite(snake[i].x, snake[i].y, body);

    drawTail();
    drawHead();
}

static void drawSnakeMove()
{
    if (snakeLength > 2)
        drawSprite(snake[1].x, snake[1].y, body);

    drawTail();
    drawHead();
}

// Food
static void spawnFood()
{
    while (true)
    {
        int fx = random(0, GRID_WIDTH);
        int fy = random(0, GRID_HEIGHT);

        if (levelBuffer[fy][fx] != TILE_EMPTY)
            continue;

        bool onSnake = false;
        for (int i = 0; i < snakeLength; i++)
        {
            if (snake[i].x == fx && snake[i].y == fy)
            {
                onSnake = true;
                break;
            }
        }
        if (onSnake)
            continue;

        foodX = fx;
        foodY = fy;
        foodSprite = random(0, 8);

        drawSprite(foodX, foodY, foodSprites[foodSprite]);
        return;
    }
}

// Input / movement - turning backwards ends snake
static void updateDirection()
{
    int jdx, jdy;
    joyDirection(jdx, jdy);

    if (jdx != 0 || jdy != 0) { dx = jdx; dy = jdy; }

    if (buttonPressed(BTN_Y)) { dx = 0;  dy = -1; }
    if (buttonPressed(BTN_A)) { dx = 0;  dy = 1;  }
    if (buttonPressed(BTN_B)) { dx = 1;  dy = 0;  }
    if (buttonPressed(BTN_X)) { dx = -1; dy = 0;  }
}

static bool isCrash(int hx, int hy)
{
    if (hx < 0 || hx >= GRID_WIDTH || hy < 0 || hy >= GRID_HEIGHT)
        return true;

    if (levelBuffer[hy][hx] != TILE_EMPTY)
        return true;

    for (int i = 1; i < snakeLength; i++)
        if (snake[i].x == hx && snake[i].y == hy)
            return true;

    return false;
}

static void moveSnake(int hx, int hy)
{
    for (int i = snakeLength - 1; i > 0; i--)
        snake[i] = snake[i - 1];

    snake[0] = {hx, hy};
}

static void checkFood()
{
    if (snake[0].x != foodX || snake[0].y != foodY)
        return;

    score += 10;
    playPCMAsync(coin_raw, coin_raw_length);

    if (score > highScore)
        highScore = score;

    drawScoreBar(highScore, score);

    if (snakeLength < MAX_SNAKE)
    {
        snake[snakeLength] = snake[snakeLength - 1];
        snakeLength++;
    }

    spawnFood();
}

// Game over
static bool snakeGameOver()
{
    saveIfNewRecord();

    drawGameOverScreen(score, highScore);

    waitForAudio();
    playPCMAsync(sad_raw, sad_raw_length);

    bool again = waitForStart();
    stopAudio();
    return again;
}


void runSnake()
{
    int level = selectFromList(snakeHead, "Level", snakeLevelNames, snakeLevelCount);
    if (level < 0)
        return;

    highScore = savedHighScore = loadHighScore(EEPROM_SNAKE_HIGHSCORE);

    while (true)
    {
        drawGameHeader(snakeHead);

        resetSnake();
        drawScoreBar(highScore, score);

        loadLevelFromPattern(snakeLevelList[level]);
        drawLevel();

        drawWholeSnake();
        spawnFood();

        if (!waitForStart())
            return;

        unsigned long lastMove = millis();

        while (true)
        {
            updateDirection();

            if (millis() - lastMove > MOVE_MS)
            {
                lastMove = millis();

                int hx = snake[0].x + dx;
                int hy = snake[0].y + dy;

                if (isCrash(hx, hy))
                {
                    playPCMAsync(hit_raw, hit_raw_length);

                    if (!snakeGameOver())
                        return;

                    level = selectFromList(snakeHead, "Level", snakeLevelNames, snakeLevelCount);
                    if (level < 0)
                        return;

                    break;
                }

                drawTile(snake[snakeLength - 1].x, snake[snakeLength - 1].y);
                moveSnake(hx, hy);
                checkFood();
                drawSnakeMove();
            }

            if (selectLongHold())
            {
                saveIfNewRecord();
                return;
            }
        }
    }
}