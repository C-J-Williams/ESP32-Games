#include "OTAUpdate.h"

#include <WiFi.h>
#include <ArduinoOTA.h>

#include "Buttons.h"
#include "TFT.h"

#define OTA_NAME      "Games_Machine"
#define OTA_PASSWORD  "games123"

static void drawLabelValue(int y, const char* label, const char* value)
{
    tft.setCursor(10, y);
    tft.setTextColor(ST77XX_WHITE);
    tft.print(label);
    tft.setTextColor(ST77XX_YELLOW);
    tft.print(value);
}

void runOTAMode()
{
    WiFi.mode(WIFI_AP);
    WiFi.softAP(OTA_NAME, OTA_PASSWORD);

    ArduinoOTA.setHostname(OTA_NAME);
    ArduinoOTA.setPassword(OTA_PASSWORD);
    ArduinoOTA.begin();

    tft.fillScreen(ST77XX_BLACK);

    tft.setTextColor(ST77XX_WHITE);
    tft.setTextSize(3);
    tft.setCursor(10, 10);
    tft.print("OTA UPDATE");
    tft.setCursor(11, 10);
    tft.print("OTA UPDATE");

    tft.setTextSize(2);
    tft.setTextColor(ST77XX_GREEN);
    tft.setCursor(10, 50);
    tft.print("OTA Ready");

    drawLabelValue(90,  "SSID: ",     OTA_NAME);
    drawLabelValue(115, "Password: ", OTA_PASSWORD);
    drawLabelValue(140, "IP: ",       WiFi.softAPIP().toString().c_str());

    drawExitHint("Press SELECT to Exit");

    while (true)
    {
        ArduinoOTA.handle();

        if (buttonPressed(BTN_SELECT))
        {
            ArduinoOTA.end();
            WiFi.softAPdisconnect(true);
            WiFi.mode(WIFI_OFF);
            return;
        }

        delay(10);
    }
}