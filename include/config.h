#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include "led.h"

#define WIFI_AP_SSID "Hannas Kunst Projekt"
#define WIFI_AP_PASSWORD "12345678"

#define HTTP_PORT 80
#define DNS_PORT 53

struct Config
{
    uint32_t magic;

    uint32_t color;

    /// Speed in the range [0, 100],
    // where 0 is the slowest and 100 is the fastest.
    uint8_t speed;

    /// The timing offset between pixels in a strip
    /// In the range [-100, 100]
    int8_t pixelOffset;

    /// Values for the bump function that defines the pulse shape.
    float bump1X, bump1Height,
        bump2X, bump2Height;
};

// XORing this with the sizeof(Config) makes sure
// that the any stored config is invalidated when
// the struct changes.
#define CONFIG_MAGIC (0xDEADBEEF ^ sizeof(Config))

/// Global config
extern Config cfg;

void storeConfig(const Config &config);

void loadDefaultConfig(Config &config);

void loadConfig(Config &config);

#endif // CONFIG_H