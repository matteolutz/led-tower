#include "config.h"
#include <EEPROM.h>

void storeConfig(const Config &config)
{
    EEPROM.begin(sizeof(Config));
    EEPROM.put(0, config);
    EEPROM.commit();
}

void loadDefaultConfig(Config &config)
{
    config.magic = CONFIG_MAGIC;
    config.color = 0xFF0000;  // Default color (red)
    config.speed = 10;        // Default speed
    config.pixelOffset = -20; // Default offset

    config.bump1X = 0.15f;
    config.bump1Height = 1.0f;
    config.bump2X = 0.45f;
    config.bump2Height = 0.2f;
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