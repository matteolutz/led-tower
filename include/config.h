#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <EEPROM.h>
#include "led.h"

#define WIFI_AP_SSID "Hannas Kunst Projekt"
#define WIFI_AP_PASSWORD "12345678"

#define HTTP_PORT 80
#define DNS_PORT 53

static const LedStrip LED_STRIPS[] = {
    LedStrip(Adafruit_NeoPixel(30, 5, NEO_GRB + NEO_KHZ800), (LedStripSegment[]){{0}}, 0),
};

struct Config
{
    uint32_t magic;

    uint32_t color;
    uint8_t speed;
};

// XORing this with the sizeof(Config) makes sure
// that the any stored config is invalidated when
// the struct changes.
#define CONFIG_MAGIC (0xDEADBEEF ^ sizeof(Config))

void storeConfig(const Config &config)
{
    EEPROM.begin(sizeof(Config));
    EEPROM.put(0, config);
    EEPROM.commit();
}

void loadDefaultConfig(Config &config)
{
    config.magic = CONFIG_MAGIC;
    config.color = 0xFF0000; // Default color (red)
    config.speed = 50;       // Default speed
}

void loadConfig(Config &config)
{
    EEPROM.begin(sizeof(Config));
    EEPROM.get(0, config);

    if (config.magic != CONFIG_MAGIC)
    {
        loadDefaultConfig(config);
        storeConfig(config);
    }
}

#endif // CONFIG_H