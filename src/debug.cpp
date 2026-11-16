#include "debug.h"

#include <FreeRTOS.h>
#include "task.h"

#include "state.h"
#include "charge.h"
#include "button.h"

String inputCommand; // full string entered by user
char instruction; // parsed instruction (basically before the first space)

// parameters from the inputCommand
// using int because uint32_t seems wrong when pins are technically a byte
int pin;
int baseline;
int pressDelta;
int releaseDelta;

int readInt() {
    int value = 0;

    while (inputCommand.length() > 0 && isDigit(inputCommand[0])) {
        value = value * 10 + (inputCommand[0] - '0');
        inputCommand.remove(0, 1);
    }

    inputCommand.trim();

    return value;
}

void DebugTask(void *pvParameters) {
    Serial.begin(115200);

    while (!Serial) {
        vTaskDelay(pdMS_TO_TICKS(10)); // Wait for serial to be ready
    }

    vTaskDelay(pdMS_TO_TICKS(1000));

    Serial.println("Debug task started");

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(1000)); // Delay for 1000 milliseconds (1 second)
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
            ButtonTaskState::touchReleaseThreshold[0],
            ButtonTaskState::touchBaseline[0],
            ButtonTaskState::touchPressThreshold[0],
            ButtonTaskState::touchReading[1],
            ButtonTaskState::touchReleaseThreshold[1],
            ButtonTaskState::touchBaseline[1],
            ButtonTaskState::touchPressThreshold[1]);

        if (Serial.available() > 0) {
            inputCommand = Serial.readStringUntil('\n');
            inputCommand.trim();

            instruction = inputCommand[0];
            inputCommand.remove(0, 1);
            inputCommand.trim();
            switch (instruction) {
                case 'h':
                    Serial.println("Help:");
                    Serial.println("  c <pin> - calibrate touch sensor");
                    Serial.println("  s <pin> <baseline> <pressDelta> <releaseDelta> - save calibrations");
                    break;
                case 'c':
                    pin = readInt();
                    if (pin == 0) {
                        calibrateTouch();
                        Serial.println("Recalibrated all pins");
                    } else {
                        calibrateTouchPin(pin);
                        Serial.printf("Recalibrated pin %d\n", pin);
                    }
                    break;
                case 's':
                    pin = readInt();
                    baseline = readInt();
                    pressDelta = readInt();
                    releaseDelta = readInt();

                    ButtonTaskState::touchBaseline[pin] = baseline;
                    ButtonTaskState::touchPressThreshold[pin] = baseline + pressDelta;
                    ButtonTaskState::touchReleaseThreshold[pin] = baseline - releaseDelta;
                    Serial.printf("Updated pin %d, baseline %d, pressDelta %d, releaseDelta %d\n", pin, baseline, pressDelta, releaseDelta);
                    break;
            }
        }
    }
}