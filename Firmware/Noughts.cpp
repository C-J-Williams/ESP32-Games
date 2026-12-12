#include "Noughts.h"
#include "Globals.h"
#include "Buttons.h"
#include "Joystick.h"
#include "TFT.h"
#include "Levels.h"
#include "GameUI.h"
#include "Sprites.h"
#include "Audio.h"
#include "AudioAssets.h"

// Board is 3x3 cells of 72x52 inside the brick border (y 64..224, x 16..304).

static const char* const noughtsField[GRID_HEIGHT] = {
    "1CDCDCDCDCDCDCDCDCD1",
    "D..................C",
    "C..................D",
    "D..................C",
    "C..................D",
    "D..................C",
    "C..................D",
    "D..................C",
    "C..................D",
    "D..................C",
    "C..................D",
    "1DCDCDCDCDCDCDCDCDC1"
};

#define CELL_W    72
#define CELL_H    52
#define BOARD_X   ((SCREEN_WIDTH - 3 * CELL_W) / 2)
#define BOARD_Y   (HEADER_HEIGHT + TILE_SIZE + 2)

#define PIECE_SIZE      66
#define PIECE_SRC_ROW   12
#define PIECE_ROWS      47

#define JOY_REPEAT_MS   300

static char board[9];
static int cursorCell = 4;

static int winsX = 0;
static int winsO = 0;
static int draws = 0;

static const uint8_t winLines[8][3] = {
    {0,1,2}, {3,4,5}, {6,7,8},
    {0,3,6}, {1,4,7}, {2,5,8},
    {0,4,8}, {2,4,6}
};


// Rules
static int findWinLine(char p)
{
    for (int i = 0; i < 8; i++)
    {
        if (board[winLines[i][0]] == p &&
            board[winLines[i][1]] == p &&
            board[winLines[i][2]] == p)
            return i;
    }
    return -1;
}

static bool boardFull()
{
    for (int i = 0; i < 9; i++)
        if (board[i] == ' ')
            return false;

    return true;
}

static int findWinningMove(char p)
{
    for (int i = 0; i < 9; i++)
    {
        if (board[i] != ' ')
            continue;

        board[i] = p;
        bool win = findWinLine(p) >= 0;
        board[i] = ' ';

        if (win)
            return i;
    }
    return -1;
}

static int getComputerMove()
{
    int move = findWinningMove('O');
    if (move >= 0) return move;

    move = findWinningMove('X');
    if (move >= 0) return move;

    if (board[4] == ' ')
        return 4;

    const int corners[4] = {0, 2, 6, 8};
    for (int i = 0; i < 20; i++)
    {
        int c = corners[random(4)];
        if (board[c] == ' ')
            return c;
    }

    int freeCells[9];
    int count = 0;
    for (int i = 0; i < 9; i++)
        if (board[i] == ' ')
            freeCells[count++] = i;

    return freeCells[random(count)];
}


// Drawing
static int cellX(int cell) { return BOARD_X + (cell % 3) * CELL_W; }
static int cellY(int cell) { return BOARD_Y + (cell / 3) * CELL_H; }

static void drawCell(int cell)
{
    int cx = cellX(cell);
    int cy = cellY(cell);

    tft.fillRect(cx + 1, cy + 1, CELL_W - 1, CELL_H - 1, ST77XX_BLACK);

    const unsigned short* piece = nullptr;
    if (board[cell] == 'X') piece = x;
    if (board[cell] == 'O') piece = o;

    if (piece)
    {
        tft.drawRGBBitmap(
            cx + (CELL_W - PIECE_SIZE) / 2,
            cy + 2,
            piece + PIECE_SRC_ROW * PIECE_SIZE,
            PIECE_SIZE,
            PIECE_ROWS
        );
    }
}

static void drawCellFrame(int cell, uint16_t colour)
{
    int cx = cellX(cell);
    int cy = cellY(cell);

    tft.drawRect(cx + 1, cy + 1, CELL_W - 2, CELL_H - 2, colour);
    tft.drawRect(cx + 2, cy + 2, CELL_W - 4, CELL_H - 4, colour);
}

static void drawCursor(int cell)
{
    drawCellFrame(cell, ST77XX_YELLOW);
}

static void drawBoard()
{
    for (int i = 1; i < 3; i++)
    {
        tft.drawFastVLine(BOARD_X + i * CELL_W, BOARD_Y, 3 * CELL_H, ST77XX_WHITE);
        tft.drawFastHLine(BOARD_X, BOARD_Y + i * CELL_H, 3 * CELL_W, ST77XX_WHITE);
    }

    for (int i = 0; i < 9; i++)
        drawCell(i);
}

static void drawTurnStatus(int mode, char currentPlayer)
{
    char tally[20];
    snprintf(tally, sizeof(tally), "X:%d O:%d D:%d",
             min(winsX, 99), min(winsO, 99), min(draws, 99));

    const char* turn;
    if (mode == 0)
        turn = (currentPlayer == 'X') ? "Your turn" : "CPU turn";
    else
        turn = (currentPlayer == 'X') ? "X's turn" : "O's turn";

    drawHeaderText(tally, ST77XX_GREEN, turn, ST77XX_WHITE);
}

// Input
static void updateCursor()
{
    int dx = 0;
    int dy = 0;

    if (buttonPressed(BTN_X))      dx = -1;
    else if (buttonPressed(BTN_B)) dx =  1;

    if (buttonPressed(BTN_Y))      dy = -1;
    else if (buttonPressed(BTN_A)) dy =  1;

    static int lastJdx = 0;
    static int lastJdy = 0;
    static uint32_t lastJoyMove = 0;

    int jdx, jdy;
    joyDirection(jdx, jdy);

    if ((jdx != 0 || jdy != 0) &&
        (jdx != lastJdx || jdy != lastJdy || millis() - lastJoyMove > JOY_REPEAT_MS))
    {
        if (dx == 0) dx = jdx;
        if (dy == 0) dy = jdy;
        lastJoyMove = millis();
    }

    lastJdx = jdx;
    lastJdy = jdy;

    if (dx == 0 && dy == 0)
        return;

    int col = (cursorCell % 3 + dx + 3) % 3;
    int row = (cursorCell / 3 + dy + 3) % 3;

    drawCell(cursorCell);
    cursorCell = row * 3 + col;
    drawCursor(cursorCell);
}

// One game
static bool placePiece(int cell, char player, int mode)
{
    board[cell] = player;
    drawCell(cell);
    if (cell == cursorCell)
        drawCursor(cell);

    playPCMAsync(jump_raw, jump_raw_length);

    int line = findWinLine(player);

    if (line >= 0)
    {
        for (int i = 0; i < 3; i++)
            drawCellFrame(winLines[line][i], ST77XX_GREEN);

        if (player == 'X') winsX++;
        else               winsO++;

        const char* msg;
        if (mode == 0)
            msg = (player == 'X') ? "You Win!" : "CPU Wins";
        else
            msg = (player == 'X') ? "X Wins!" : "O Wins!";

        drawHeaderText(msg, ST77XX_YELLOW, "Press START", ST77XX_RED);

        waitForAudio();
        if (mode == 0 && player == 'O')
            playPCMAsync(sad_raw, sad_raw_length);
        else
            playPCMAsync(win_raw, win_raw_length);

        return true;
    }

    if (boardFull())
    {
        draws++;
        drawHeaderText("Draw!", ST77XX_YELLOW, "Press START", ST77XX_RED);

        waitForAudio();
        playPCMAsync(hit_raw, hit_raw_length);
        return true;
    }

    return false;
}

static bool endOfGame()
{
    bool again = waitForStart();
    stopAudio();
    return again;
}

static bool playGame(int mode)
{
    for (int i = 0; i < 9; i++)
        board[i] = ' ';

    cursorCell = 4;
    char currentPlayer = 'X';

    drawGameHeader(crossHead);
    loadLevelFromPattern(noughtsField);
    drawLevel();
    drawBoard();
    drawCursor(cursorCell);
    drawTurnStatus(mode, currentPlayer);

    bool startReleased = false;

    while (true)
    {
        if (selectLongHold())
            return false;

        // Computer's turn
        if (mode == 0 && currentPlayer == 'O')
        {
            delay(400);

            if (placePiece(getComputerMove(), 'O', mode))
                return endOfGame();

            currentPlayer = 'X';
            drawTurnStatus(mode, currentPlayer);
            startReleased = false;
            continue;
        }

        updateCursor();

        int startState = digitalRead(BTN_START);
        if (startState == HIGH) startReleased = true;

        if (startState == LOW && startReleased)
        {
            startReleased = false;

            if (board[cursorCell] == ' ')
            {
                if (placePiece(cursorCell, currentPlayer, mode))
                    return endOfGame();

                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
                drawTurnStatus(mode, currentPlayer);
            }
        }

        delay(5);
    }
}

void runNoughts()
{
    static const char* const modeNames[] = { "1 Player", "2 Player" };

    randomSeed(millis());

    int mode = selectFromList(crossHead, "Mode", modeNames, 2);
    if (mode < 0)
        return;

    winsX = 0;
    winsO = 0;
    draws = 0;

    while (playGame(mode))
    {
    }
}