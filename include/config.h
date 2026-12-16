#ifndef CONFIG_H
#define CONFIG_H

#define WIFI_AP_SSID "Hannas Kunst Projekt"
#define WIFI_AP_PASSWORD "12345678"

#define HTTP_PORT 80
#define DNS_PORT 53

#include <Arduino.h>
#include <EEPROM.h>

#define CONFIG_MAGIC 0xDEADBEEF

struct Config
{
    uint32_t magic;
    char name[32];
    int age;
};

void storeConfig(const Config &config)
{
    EEPROM.begin(sizeof(Config));
    EEPROM.put(0, config);
    EEPROM.commit();
}

void loadConfig(Config &config)
{
    EEPROM.begin(sizeof(Config));
    EEPROM.get(0, config);

    if (config.magic != CONFIG_MAGIC)
    {
        // Set default values if magic number doesn't match
        config.magic = CONFIG_MAGIC;
        strncpy(config.name, "Default Name", sizeof(config.name));
        config.age = 0;
        storeConfig(config);
    }
}

#endif // CONFIG_H