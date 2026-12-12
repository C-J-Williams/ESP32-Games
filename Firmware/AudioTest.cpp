#include "AudioTest.h"
#include "Globals.h"
#include "Buttons.h"
#include "TFT.h"
#include "Audio.h"
#include "AudioAssets.h"

struct Clip {
    const char* name;
    const uint8_t* data;
    const size_t& length;
};

static const Clip clips[] = {
    { "Coin",    coin_raw,    coin_raw_length    },
    { "Explode", explode_raw, explode_raw_length },
    { "Hit",     hit_raw,     hit_raw_length     },
    { "Jump",    jump_raw,    jump_raw_length    },
    { "Power",   power_raw,   power_raw_length   },
    { "Fart",    fart_raw,    fart_raw_length    },
    { "Sad",     sad_raw,     sad_raw_length     },
    { "Win",     win_raw,     win_raw_length     }
};

static const int CLIP_COUNT = sizeof(clips) / sizeof(clips[0]);

void runAudioTest() {

    tft.fillScreen(ST77XX_BLACK);

    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(3);
    tft.setCursor(10, 10);
    tft.print("AUDIO TEST");
    tft.setCursor(11, 10);
    tft.print("AUDIO TEST");

    tft.setTextSize(2);
    tft.setCursor(10, 50);
    tft.print("X or B select sound");
    tft.setCursor(10, 70);
    tft.print("A Y START to play.");

    drawExitHint();

    int index = 0;
    int lastIndex = -1;

    while (true) {

        if (index != lastIndex) {
            tft.fillRect(10, 120, 180, 24, ST77XX_BLACK);
            tft.setTextColor(ST77XX_CYAN);
            tft.setTextSize(2);
            tft.setCursor(10, 120);
            tft.print("Clip: ");
            tft.print(clips[index].name);
            lastIndex = index;
        }

        if (buttonPressed(BTN_B))
            index = (index + 1) % CLIP_COUNT;

        if (buttonPressed(BTN_X))
            index = (index + CLIP_COUNT - 1) % CLIP_COUNT;

        if (buttonPressed(BTN_A) || buttonPressed(BTN_Y) || buttonPressed(BTN_START))
            playPCMAsync(clips[index].data, clips[index].length);

        if (selectLongHold()) {
            stopAudio();
            return;
        }

        delay(5);
    }
}