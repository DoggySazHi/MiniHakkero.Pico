#ifndef BUTTON_H
#define BUTTON_H

#include "constants.h"

#include <Arduino.h>

void ButtonTask(void *pvParameters);

// Measure the baseline of every touch pad (do not touch them!) and update thresholds
void calibrateTouch();
void calibrateTouchPin(int touchIndex);

class ButtonTaskState {
public:
    static bool buttons[BUTTON_COUNT];
    static bool rawButtons[BUTTON_COUNT];
    static pin_size_t buttonPins[BUTTON_COUNT];
    static unsigned long lastDebounceTime[BUTTON_COUNT];

    // Indexed by touch button (button index - TOUCH_BUTTON_FIRST)
    static uint32_t touchReading[TOUCH_BUTTON_COUNT];
    static uint32_t touchBaseline[TOUCH_BUTTON_COUNT];
    static uint32_t touchPressThreshold[TOUCH_BUTTON_COUNT];
    static uint32_t touchReleaseThreshold[TOUCH_BUTTON_COUNT];
};

#endif // BUTTON_H
