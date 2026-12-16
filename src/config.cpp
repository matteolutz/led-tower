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