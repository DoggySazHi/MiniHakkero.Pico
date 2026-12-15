#include "led.h"

#include <FreeRTOS.h>
#include <task.h>

#include "charge.h"

CRGB LEDTaskState::leds[WS2812B_LED_TOTAL];
LEDState LEDTaskState::ledState = LED_OFF;
LEDState LEDTaskState::previousLedState = LED_OFF;
// We initiaialize it to charging so it'll shut down the LEDs on bootup if the device is not charging
ChargeState LEDTaskState::previousChargeState = ChargeState::CHARGE_CHARGING;

void LEDTask(void *pvParameters) {
    FastLED.addLeds<NEOPIXEL, WS2812B_DIN>(LEDTaskState::leds, WS2812B_LED_TOTAL);

    while (1) {
        switch (LEDTaskState::ledState) {
            case LED_OFF:
                led_state_off();
                break;
            case LED_READY:
                led_state_ready();
                break;
            case LED_FIRE:
                led_state_fire();
                break;
            default:
                break;
        }

        LEDTaskState::previousLedState = LEDTaskState::ledState;
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void led_state_off() {
    FastLED.clear();

    if (LEDTaskState::previousChargeState != ChargeTaskState::chargeState || LEDTaskState::previousLedState != LEDTaskState::ledState) {
        // Check if we need to turn off/on the LED rings
        if (ChargeTaskState::chargeState == CHARGE_NOT_CHARGING) {
            FastLED.clear(true);
            digitalWrite(WS2812B_EN, LOW);
        } else {
            digitalWrite(WS2812B_EN, HIGH);
        }

        LEDTaskState::previousChargeState = ChargeTaskState::chargeState;
    }

    if (ChargeTaskState::chargeState == CHARGE_CHARGING) {
        // If charging, show a pulsing red light on the inner ring
        FastLED.clear();
        uint8_t brightness = (sin(millis() / 1000.0 * 2 * PI) + 1) / 2 * WS2812B_LED_CHARGE_BRIGHTNESS; // Pulsing effect
        for (int i = WS2812B_LED_OUTER; i < WS2812B_LED_TOTAL; ++i) {
            LEDTaskState::leds[i] = CRGB(brightness, 0, 0); // Red
        }
        FastLED.show();
    } else if (ChargeTaskState::chargeState == CHARGE_FULLY_CHARGED) {
        FastLED.clear();
        // If fully charged, show a solid green light on the inner ring
        for (int i = WS2812B_LED_OUTER; i < WS2812B_LED_TOTAL; ++i) {
            LEDTaskState::leds[i] = CRGB(0, WS2812B_LED_CHARGE_BRIGHTNESS, 0); // Green
        }
        FastLED.show();
    }
}

void led_state_ready() {
    digitalWrite(WS2812B_EN, HIGH);

    // Rainbow pattern for the outer ring
    for (int i = 0; i < WS2812B_LED_OUTER; ++i) {
        uint8_t hue = (i * 255) / WS2812B_LED_OUTER;
        hue = (hue + (millis() / 10)) % 255;
        LEDTaskState::leds[i] = CHSV(hue, 255, 255);
    }

    for (int i = WS2812B_LED_OUTER; i < WS2812B_LED_TOTAL; ++i) {
        LEDTaskState::leds[i] = CRGB::Black;
    }

    FastLED.show();
}

void led_state_fire() {
    digitalWrite(WS2812B_EN, HIGH);

    // All white, with some rainbow on the outer ring (darkened)
    for (int i = 0; i < WS2812B_LED_OUTER; ++i) {
        uint8_t hue = (i * 255) / WS2812B_LED_OUTER;
        hue = (hue + (millis() / 10)) % 255;
        LEDTaskState::leds[i] = CHSV(hue, 255, 150);
    }
    
    for (int i = WS2812B_LED_OUTER; i < WS2812B_LED_TOTAL; ++i) {
        LEDTaskState::leds[i] = CRGB::White;
    }

    FastLED.show();
}
