#include "Audio.h"

I2SClass I2S(I2S_PORT);

static TaskHandle_t audioTaskHandle = nullptr;
static portMUX_TYPE audioMux = portMUX_INITIALIZER_UNLOCKED;

static const uint8_t* pendingRaw = nullptr;
static size_t pendingLength = 0;
static bool pendingNew = false;
static volatile bool playing = false;

static void audioTask(void*)
{
    static int16_t buffer[256];

    const uint8_t* raw = nullptr;
    size_t length = 0;
    size_t pos = 0;

    for (;;)
    {
        portENTER_CRITICAL(&audioMux);
        if (pendingNew)
        {
            raw = pendingRaw;
            length = pendingLength;
            pos = 0;
            pendingNew = false;
        }
        portEXIT_CRITICAL(&audioMux);

        if (raw == nullptr)
        {
            ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
            continue;
        }

        int batch = min((size_t)256, length - pos);
        int samples = batch / 2;

        for (int i = 0; i < samples; i++)
        {
            int16_t sample = (int16_t)(raw[pos + i * 2] | (raw[pos + i * 2 + 1] << 8));
            sample = (sample * volumePercent) / 100;

            buffer[i * 2]     = sample;  // left
            buffer[i * 2 + 1] = sample;  // right
        }

        I2S.write((const uint8_t*)buffer, samples * 2 * sizeof(int16_t));
        pos += batch;

        if (pos >= length)
        {
            raw = nullptr;

            portENTER_CRITICAL(&audioMux);
            if (!pendingNew)
                playing = false;
            portEXIT_CRITICAL(&audioMux);
        }
    }
}

void initAudio()
{
    I2S.setPins(I2S_BCLK, I2S_LRCLK, I2S_DOUT);

    I2S.begin(
        I2S_MODE_STD,
        SAMPLE_RATE,
        I2S_DATA_BIT_WIDTH_16BIT,
        I2S_SLOT_MODE_STEREO
    );

    xTaskCreatePinnedToCore(audioTask, "audio", 4096, nullptr, 2, &audioTaskHandle, 0);
}

void playPCMAsync(const uint8_t* raw, size_t length)
{
    if (raw == nullptr || length < 2 || audioTaskHandle == nullptr)
        return;

    portENTER_CRITICAL(&audioMux);
    pendingRaw = raw;
    pendingLength = length;
    pendingNew = true;
    playing = true;
    portEXIT_CRITICAL(&audioMux);

    xTaskNotifyGive(audioTaskHandle);
}

void stopAudio()
{
    portENTER_CRITICAL(&audioMux);
    pendingRaw = nullptr;
    pendingLength = 0;
    pendingNew = true;
    playing = false;
    portEXIT_CRITICAL(&audioMux);
}

void waitForAudio()
{
    while (audioBusy())
        delay(1);
}

bool audioBusy()
{
    return playing;
}