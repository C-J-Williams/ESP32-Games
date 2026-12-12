//partition as No FS 4MB (2MB APP x2) is using the 4mb chip.

#include <EEPROM.h>
#include "Globals.h"
#include "Buttons.h"
#include "Joystick.h"
#include "TFT.h"
#include "Audio.h"

#include "Menu.h"

#include "Snake.h"
#include "Pong.h"
#include "Noughts.h"
#include "VolumeMenu.h"
#include "SpriteTest.h"
#include "AudioTest.h"
#include "HardwareTest.h"
#include "OTAUpdate.h"

void setup() {
    EEPROM.begin(EEPROM_SIZE);
    loadVolume();

    initButtons();
    initJoystick();
    initAudio();
    initTFT();
}

void loop() {
    switch (runMenu()) {
        case MENU_SNAKE:       runSnake();        break;
        case MENU_PONG:        runPong();         break;
        case MENU_NOUGHTS:     runNoughts();      break;
        case MENU_VOLUME:      runVolumeMenu();   break;
        case MENU_SPRITE_TEST: runSpriteTest();   break;
        case MENU_AUDIO_TEST:  runAudioTest();    break;
        case MENU_HW_TEST:     runHardwareTest(); break;
        case MENU_OTA:         runOTAMode();      break;
    }
}