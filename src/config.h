#ifndef CONFIG_H
#define CONFIG_H

#include "constants.h"

#include <Arduino.h>

struct ConfigObject {
    // Indexed by touch button (button index - TOUCH_BUTTON_FIRST)
    uint32_t touchReading[TOUCH_BUTTON_COUNT];
    uint32_t touchBaseline[TOUCH_BUTTON_COUNT];
    uint32_t touchPressThreshold[TOUCH_BUTTON_COUNT];
    uint32_t touchReleaseThreshold[TOUCH_BUTTON_COUNT];
};

class Config {
private:
    static bool initialized;
    static ConfigObject config;
    static void initialize();
public:
    static ConfigObject* loadConfig();
    static ConfigObject* loadConfig(bool reread);
    static void saveConfig(); // mutate in place
};

#endif // CONFIG_Hı