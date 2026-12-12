#include "Pong.h"
#include "Globals.h"
#include "Buttons.h"
#include "Joystick.h"
#include "TFT.h"
#include "Levels.h"
#include "GameUI.h"
#include "Sprites.h"
#include "Audio.h"
#include "AudioAssets.h"

// Play field
static const char* const pongField[GRID_HEIGHT] = {
    "BBBBBBBBBBBBBBBBBBB1",
    "...................B",
    "...................B",
    "...................2",
    "...................2",
    "...................B",
    "...................B",
    "...................2",
    "...................2",
    "...................B",
    "...................B",
    "BBBBBBBBBBBBBBBBBBB1"
};

#define FIELD_TOP      (HEADER_HEIGHT + TILE_SIZE)
#define FIELD_BOTTOM   (HEADER_HEIGHT + (GRID_HEIGHT - 1) * TILE_SIZE)
#define FIELD_RIGHT    ((GRID_WIDTH - 1) * TILE_SIZE)

#define BALL_SIZE      16
#define PADDLE_WIDTH   12
#define PADDLE_HEIGHT  40
#define PADDLE_X       8

#define PADDLE_MIN_Y   FIELD_TOP
#define PADDLE_MAX_Y   (FIELD_BOTTOM - PADDLE_HEIGHT)

#define JOY_DEADZONE     300
#define PADDLE_MAX_SPEED 8
#define PADDLE_BTN_SPEED 5

#define FRAME_MS       20

static unsigned long score = 0;
static unsigned long highScore = 0;
static unsigned long savedHighScore = 0;

static int paddleY, oldPaddleY;
static int ballX, ballY, oldBallX, oldBallY;
static int ballDX, ballDY;
static int joyCentreY = 2048;
static uint16_t paddleColour = ST77XX_CYAN;

static const uint16_t levelColours[5] = {
    ST77XX_CYAN, ST77XX_GREEN, ST77XX_YELLOW, ST77XX_MAGENTA, ST77XX_RED
};

// Setup
static void resetPong()
{
    score = 0;

    paddleY = oldPaddleY = (PADDLE_MIN_Y + PADDLE_MAX_Y) / 2;

    ballX = oldBallX = 150;
    ballY = oldBallY = (FIELD_TOP + FIELD_BOTTOM - BALL_SIZE) / 2;

    ballDX = -3;
    ballDY = random(0, 2) ? 1 : -1;

    paddleColour = levelColours[0];

    joyCentreY = joyY();
    if (joyCentreY < 1000 || joyCentreY > 3000)
        joyCentreY = 2048;
}

static void saveIfNewRecord()
{
    if (highScore > savedHighScore)
    {
        saveHighScore(EEPROM_PONG_HIGHSCORE, highScore);
        savedHighScore = highScore;
    }
}

// Paddle
static void updatePaddle()
{
    int offset = joyY() - joyCentreY;
    int move = 0;

    if (offset < -JOY_DEADZONE)
        move = -map(-offset, JOY_DEADZONE, joyCentreY, 1, PADDLE_MAX_SPEED);
    else if (offset > JOY_DEADZONE)
        move = map(offset, JOY_DEADZONE, 4095 - joyCentreY, 1, PADDLE_MAX_SPEED);

    move = constrain(move, -PADDLE_MAX_SPEED, PADDLE_MAX_SPEED);

    if (buttonDown(BTN_Y)) move = -PADDLE_BTN_SPEED;
    if (buttonDown(BTN_A)) move =  PADDLE_BTN_SPEED;

    paddleY = constrain(paddleY + move, PADDLE_MIN_Y, PADDLE_MAX_Y);
}

static void drawPaddle()
{
    tft.fillRoundRect(PADDLE_X, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT, 4, paddleColour);
    tft.drawRoundRect(PADDLE_X, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT, 4, ST77XX_WHITE);
}

static void erasePaddleTrail()
{
    if (paddleY > oldPaddleY)
        tft.fillRect(PADDLE_X, oldPaddleY, PADDLE_WIDTH, paddleY - oldPaddleY, ST77XX_BLACK);
    else if (paddleY < oldPaddleY)
        tft.fillRect(PADDLE_X, paddleY + PADDLE_HEIGHT, PADDLE_WIDTH, oldPaddleY - paddleY, ST77XX_BLACK);
}

// Ball
static void drawBall()
{
    tft.drawRGBBitmap(ballX, ballY, ball, BALL_SIZE, BALL_SIZE);
}

static void applyBounceVariation(int speed)
{
    int chance = min(15 + (int)(score / 10) * 10, 50);

    if (random(100) < chance)
        ballDY = constrain(ballDY + (int)random(-2, 3), -speed, speed);

    if (ballDY == 0)
        ballDY = random(0, 2) ? 1 : -1;
}

// Returns true if the ball hit the paddle
static bool checkPaddleHit()
{
    if (!(ballDX < 0 &&
          ballX <= PADDLE_X + PADDLE_WIDTH &&
          ballX + BALL_SIZE >= PADDLE_X &&
          ballY + BALL_SIZE >= paddleY &&
          ballY <= paddleY + PADDLE_HEIGHT))
        return false;

    ballX = PADDLE_X + PADDLE_WIDTH + 1;
    playPCMAsync(hit_raw, hit_raw_length);

    int paddleCentre = paddleY + PADDLE_HEIGHT / 2;
    int ballCentre = ballY + BALL_SIZE / 2;

    int level = min((int)(score / 10), 4);
    int speed = 3 + level;

    ballDX = speed;
    ballDY = constrain((ballCentre - paddleCentre) / 6, -speed, speed);
    if (ballDY == 0)
        ballDY = random(0, 2) ? 1 : -1;

    applyBounceVariation(speed);

    score++;
    paddleColour = levelColours[level];

    if (score > highScore)
        highScore = score;

    drawScoreBar(highScore, score);
    return true;
}


// Game over
static bool pongGameOver()
{
    saveIfNewRecord();

    drawGameOverScreen(score, highScore);

    waitForAudio();
    playPCMAsync(sad_raw, sad_raw_length);

    bool again = waitForStart();
    stopAudio();
    return again;
}

void runPong()
{
    highScore = savedHighScore = loadHighScore(EEPROM_PONG_HIGHSCORE);
    randomSeed(millis());

    while (true)
    {
        drawGameHeader(pongHead);

        resetPong();
        drawScoreBar(highScore, score);

        loadLevelFromPattern(pongField);
        drawLevel();

        drawPaddle();
        drawBall();

        if (!waitForStart())
            return;

        unsigned long lastFrame = millis();

        while (true)
        {
            if (millis() - lastFrame >= FRAME_MS)
            {
                lastFrame = millis();

                updatePaddle();

                tft.fillRect(oldBallX, oldBallY, BALL_SIZE, BALL_SIZE, ST77XX_BLACK);

                ballX += ballDX;
                ballY += ballDY;

                if (ballY <= FIELD_TOP)
                {
                    ballY = FIELD_TOP;
                    ballDY = abs(ballDY);
                    playPCMAsync(hit_raw, hit_raw_length);
                }

                if (ballY >= FIELD_BOTTOM - BALL_SIZE)
                {
                    ballY = FIELD_BOTTOM - BALL_SIZE;
                    ballDY = -abs(ballDY);
                    playPCMAsync(hit_raw, hit_raw_length);
                }

                if (ballX >= FIELD_RIGHT - BALL_SIZE)
                {
                    ballX = FIELD_RIGHT - BALL_SIZE;
                    ballDX = -abs(ballDX);
                    applyBounceVariation(abs(ballDX));
                    playPCMAsync(hit_raw, hit_raw_length);
                }

                bool hit = checkPaddleHit();

                if (ballX < 0)
                {
                    if (pongGameOver())
                        break;

                    return;
                }

                bool ballWasNearPaddle = oldBallX <= PADDLE_X + PADDLE_WIDTH;

                if (paddleY != oldPaddleY || hit || ballWasNearPaddle)
                {
                    erasePaddleTrail();
                    drawPaddle();
                }

                drawBall();

                oldPaddleY = paddleY;
                oldBallX = ballX;
                oldBallY = ballY;
            }

            if (selectLongHold())
            {
                saveIfNewRecord();
                return;
            }
        }
    }
}