#include "debug.h"

#include <FreeRTOS.h>
#include "task.h"

#include "state.h"
#include "charge.h"
#include "button.h"
#include "config.h"

ConfigObject* config;

String inputCommand; // full string entered by user
char instruction; // parsed instruction (basically before the first space)

// debug mode state
int logSpeed = 1000; // ms delay
bool webPrint = false; // for the web config tool
bool prettyPrint = true; // for direct serial output

// parameters from the inputCommand
// using int because uint32_t seems wrong when pins are technically a byte
int pin;
int baseline;
int pressDelta;
int releaseDelta;
int pressThreshold;
int releaseThreshold;

int readInt() {
    int value = 0;

    while (inputCommand.length() > 0 && isDigit(inputCommand[0])) {
        value = value * 10 + (inputCommand[0] - '0');
        inputCommand.remove(0, 1);
    }

    inputCommand.trim();

    return value;
}

void webDebugHandler();

void DebugTask(void *pvParameters) {
    Serial.begin(115200);

    while (!Serial) {
        vTaskDelay(pdMS_TO_TICKS(10)); // Wait for serial to be ready
    }

    vTaskDelay(pdMS_TO_TICKS(1000));

    config = Config::loadConfig();

    Serial.println("Debug task started");

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(logSpeed));

        if (prettyPrint) {
            Serial.printf("\n\nTime: %d\n",
                millis());
            Serial.printf("- Hakkero State: %d\n",
                StateMachine::currentState);
            Serial.printf("- Charge State: %d (%f, %f, %f)\n",
                ChargeTaskState::chargeState,
                toVoltage(ChargeTaskState::batterySenseReading),
                toVoltage(ChargeTaskState::statSenseReading),
                toVoltage(ChargeTaskState::usbSenseReading)); 
            Serial.printf("- Button State: %d %d %d %d\n",
                ButtonTaskState::buttons[0],
                ButtonTaskState::buttons[1],
                ButtonTaskState::buttons[2],
                ButtonTaskState::buttons[3]);
            Serial.printf("- Touch (ticks): %d/%d (base %d, press >%d), %d/%d (base %d, press >%d)\n",
                ButtonTaskState::touchReading[0],
                config->touchReleaseThreshold[0],
                config->touchBaseline[0],
                config->touchPressThreshold[0],
                ButtonTaskState::touchReading[1],
                config->touchReleaseThreshold[1],
                config->touchBaseline[1],
                config->touchPressThreshold[1]);
        }

        if (webPrint) {
            Serial.printf("xa %d %d %d %d %d\n",
                StateMachine::currentState,
                ChargeTaskState::chargeState,
                ChargeTaskState::batterySenseReading,
                ChargeTaskState::statSenseReading,
                ChargeTaskState::usbSenseReading,
                millis());
            for (int i = 0; i < BUTTON_COUNT; ++i) {
                Serial.printf("xb %d %d %d %d %d %d %d\n",
                    i,
                    ButtonTaskState::buttons[i],
                    i < TOUCH_BUTTON_FIRST ? 0 : 1,
                    i < TOUCH_BUTTON_FIRST ? 0 : ButtonTaskState::touchReading[i - TOUCH_BUTTON_FIRST],
                    i < TOUCH_BUTTON_FIRST ? 0 : config->touchBaseline[i - TOUCH_BUTTON_FIRST],
                    i < TOUCH_BUTTON_FIRST ? 0 : config->touchPressThreshold[i - TOUCH_BUTTON_FIRST],
                    i < TOUCH_BUTTON_FIRST ? 0 : config->touchReleaseThreshold[i - TOUCH_BUTTON_FIRST]);
            }
        }

        if (Serial.available() > 0) {
            inputCommand = Serial.readStringUntil('\n');
            inputCommand.trim();

            instruction = inputCommand[0];
            inputCommand.remove(0, 1);
            inputCommand.trim();
            switch (instruction) {
                case 'h':
                    Serial.println("Help:");
                    Serial.println("  c [pin] - calibrate touch sensor");
                    Serial.println("  s <pin> <baseline> <pressDelta> <releaseDelta> - set calibration (not saved, use x4)");
                    break;
                case 'c':
                    if (inputCommand.length() == 0) {
                        ButtonTaskState::calibrateTouch();
                        Serial.println("Recalibrated all pins");
                        break;
                    }

                    pin = readInt();
                    if (pin < 0 || pin >= TOUCH_BUTTON_COUNT) {
                        Serial.printf("Invalid pin %d\n", pin);
                        break;
                    }

                    ButtonTaskState::calibrateTouchPin(pin);
                    Serial.printf("Recalibrated pin %d\n", pin);
                    break;
                case 's':
                    pin = readInt();
                    baseline = readInt();
                    pressDelta = readInt();
                    releaseDelta = readInt();

                    if (pin < 0 || pin >= TOUCH_BUTTON_COUNT) {
                        Serial.printf("Invalid pin %d\n", pin);
                        break;
                    }

                    config->touchBaseline[pin] = baseline;
                    config->touchPressThreshold[pin] = baseline + pressDelta;
                    config->touchReleaseThreshold[pin] = baseline + releaseDelta;
                    Serial.printf("Updated pin %d, baseline %d, pressDelta %d, releaseDelta %d\n", pin, baseline, pressDelta, releaseDelta);
                    break;
                case 'x':
                    webDebugHandler();
                    break;
                default:
                    Serial.printf("Unknown instruction: %c\n", instruction);
            }
        }
    }
}

int opcode = 0;

void webDebugHandler() {
    opcode = readInt();

    switch (opcode) {
        case 0:
            logSpeed = max(readInt(), 16);
            Serial.printf("x0 %d\n", logSpeed);
            break;
        case 1:
            webPrint = readInt() != 0;
            Serial.printf("x1 %d\n", webPrint);
            break;
        case 2:
            prettyPrint = readInt() != 0;
            Serial.printf("x2 %d\n", prettyPrint);
            break;
        case 3:
            // Absolute values, as the web tool sends them (same as reported in xb)
            pin = readInt();
            baseline = readInt();
            pressThreshold = readInt();
            releaseThreshold = readInt();

            if (pin < 0 || pin >= TOUCH_BUTTON_COUNT) {
                Serial.printf("x3 invalid pin %d\n", pin);
                break;
            }

            config->touchBaseline[pin] = baseline;
            config->touchPressThreshold[pin] = pressThreshold;
            config->touchReleaseThreshold[pin] = releaseThreshold;
            Serial.printf("x3 %d %d %d %d\n", pin, baseline, pressThreshold, releaseThreshold);
            break;
        case 4:
            if (!Config::isMounted()) {
                Serial.printf("x4 error filesystem not mounted\n");
            } else if (!Config::saveConfig()) {
                Serial.printf("x4 error write failed\n");
            } else {
                Serial.printf("x4\n");
            }
            break;
        case 5:
            Config::loadConfig(true);
            if (Config::hasSavedConfig()) {
                Serial.printf("x5\n");
            } else {
                Serial.printf("x5 error no valid saved config\n");
            }
            break;
        case 6:
            Serial.printf("x6\n");
            vTaskDelay(pdMS_TO_TICKS(1000));
            rp2040.rebootToBootloader();
            break;
        case 7:
            Serial.printf("x7\n");
            if (Config::hasSavedConfig()) {
                if (Config::deleteConfig()) {
                    Serial.printf("x7\n");
                } else {
                    Serial.printf("x7 error delete failed\n");
                }
            } else {
                Serial.printf("x7 error no valid saved config\n");
            }
            break;
        default:
            Serial.printf("x%d ?\n", opcode);
    }
}
