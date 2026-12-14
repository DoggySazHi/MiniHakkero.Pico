#ifndef CONFIG_H
#define CONFIG_H

#include "constants.h"

#include <Arduino.h>

struct ConfigObject {
    // Indexed by touch button (button index - TOUCH_BUTTON_FIRST)
    uint32_t touchBaseline[TOUCH_BUTTON_COUNT];
    uint32_t touchPressThreshold[TOUCH_BUTTON_COUNT];
    uint32_t touchReleaseThreshold[TOUCH_BUTTON_COUNT];
};

class Config {
private:
    static bool initialized;
    static bool mounted;
    static bool loadedFromFile;
    static ConfigObject config;
    static void initialize();
public:
    static ConfigObject* loadConfig();
    // Returns the config in place; check hasSavedConfig() to see whether the file was read
    static ConfigObject* loadConfig(bool reread);
    static bool saveConfig(); // mutate in place
    static bool isMounted();
    static bool hasSavedConfig();
    static bool deleteConfig();
};

#endif // CONFIG_H
