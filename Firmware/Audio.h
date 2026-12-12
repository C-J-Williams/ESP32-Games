#ifndef AUDIO_H
#define AUDIO_H

#include <Arduino.h>
#include <ESP_I2S.h>
#include "Globals.h"

#define SAMPLE_RATE 16000
#define I2S_PORT I2S_NUM_0

extern I2SClass I2S;

void initAudio();

void playPCMAsync(const uint8_t* raw, size_t length);

void stopAudio();

void waitForAudio();

bool audioBusy();

#endif