/*
 * Voltage sense pins (analog)
 */

#define BAT_SENSE 26
#define STAT_SENSE 27
#define USB_SENSE 28

#define CHARGE_INPUT_THRESHOLD 500

/*
 * Buttons
 */

// Physical buttons
#define BUTTON_1 20
#define BUTTON_2 21
// Not actually used, just... exists?
#define BUTTON_5 10

// Touch-capacitive buttons
#define BUTTON_3 12
#define BUTTON_4 13

#define BUTTON_COUNT 4
#define DEBOUNCE_DELAY 50 // milliseconds

// Buttons [0, TOUCH_BUTTON_FIRST) are physical, the rest are touch-capacitive
#define TOUCH_BUTTON_FIRST 2
#define TOUCH_BUTTON_COUNT (BUTTON_COUNT - TOUCH_BUTTON_FIRST)

// Something something RC circuit - charge the pad, see how long it takes to discharge
#define TOUCH_CHARGE_US 5
#define TOUCH_MAX_TICKS 8000 // we are truly lost if this happens
#define TOUCH_SAMPLES 6
#define TOUCH_CALIBRATION_SAMPLES 32
#define TOUCH_SETTLE_MS 100
#define TOUCH_MIN_DELTA 40

/*
 * Debug pins
 */
#define DEBUG_TX 0
#define DEBUG_RX 1

/*
 * Speaker pins
 */
#define SPEAKER_SDA 2
#define SPEAKER_SCL 3
#define SPEAKER_LRC 4
#define SPEAKER_SD 6

#define AUDIO_FILE_NAME "master_spark_mono.wav"
#define AUDIO_BUFFER_SIZE 1024
// 0-100, does not go over 100 because no clamping
#define AUDIO_VOLUME_PERCENT 100
// 1 for loop, 0 for no loop
// Useful for testing if you soldered the MAX98357A correctly...
#define AUDIO_LOOP 0
// Control SD_MODE to save power, but it gets angry if you send audio too early or cut it out mid-playback
#define AUDIO_AMP_STARTUP_MS 5
#define AUDIO_AMP_SHUTDOWN_MS 100

/*
 * WS2812B LED pin
 */
#define WS2812B_DIN 8
#define WS2812B_EN 11
// Number of LEDs in the outer ring (ready)
#define WS2812B_LED_OUTER 8
// Number of LEDs in the inner ring (firing)
#define WS2812B_LED_INNER 8

#define WS2812B_LED_TOTAL (WS2812B_LED_OUTER + WS2812B_LED_INNER)

#define WS2812B_LED_CHARGE_BRIGHTNESS 10

/*
 * Config
 */
#define CONFIG_FILE_NAME "/config.dat"
