#ifndef BUTTON_H
#define BUTTON_H

#include "constants.h"
#include "config.h"

#include <Arduino.h>

void ButtonTask(void *pvParameters);

class ButtonTaskState {
private:
    static ConfigObject* config;
    static void setTouchThresholds(int touchIndex, uint32_t baseline);
    static void readRawButtonStates();
public:
    static bool buttons[BUTTON_COUNT];
    static bool rawButtons[BUTTON_COUNT];
    static pin_size_t buttonPins[BUTTON_COUNT];
    static unsigned long lastDebounceTime[BUTTON_COUNT];

    // Indexed by touch button (button index - TOUCH_BUTTON_FIRST)
    static uint32_t touchReading[TOUCH_BUTTON_COUNT];

    static void initialize();
    // Measure the baseline of every touch pad (do not touch them!) and update thresholds
    static void calibrateTouch();
    static void calibrateTouchPin(int touchIndex);
    static void updateState();
};

#endif // BUTTON_H
