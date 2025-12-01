/*******************************************************************************
 * File: config.h
 * Description: System configuration and constant definitions for Lanqiao Cup
 *              electronic competition project
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#ifndef __CONFIG_H__
#define __CONFIG_H__

/*****************************************************************************
 * Frequency Measurement Configuration
 *****************************************************************************/
#define FREQ_MIN                    500      // Minimum valid frequency (Hz)
#define FREQ_THRESHOLD_DEFAULT      2000     // Default frequency threshold (Hz)
#define FREQ_THRESHOLD_MIN          1000     // Minimum threshold (Hz)
#define FREQ_THRESHOLD_MAX          9000     // Maximum threshold (Hz)
#define FREQ_THRESHOLD_STEP         1000     // Threshold adjustment step (Hz)

/*****************************************************************************
 * Calibration Configuration
 *****************************************************************************/
#define CALIBRATION_DEFAULT         0        // Default calibration value
#define CALIBRATION_MAX             800      // Maximum calibration value
#define CALIBRATION_MIN             -800     // Minimum calibration value
#define CALIBRATION_STEP            100      // Calibration adjustment step

/*****************************************************************************
 * DAC Output Configuration
 *****************************************************************************/
#define DAC_MIN                     51       // Minimum DAC output value
#define DAC_MAX                     255      // Maximum DAC output value
#define DAC_ERROR_OUTPUT            0        // DAC output when error occurs

/*****************************************************************************
 * Key Definitions
 *****************************************************************************/
#define KEY_NONE                    0        // No key pressed
#define KEY_S4                      4        // S4 - Switch display mode
#define KEY_S5                      5        // S5 - Toggle parameter selection
#define KEY_S6                      6        // S6 - Reserved
#define KEY_S7                      7        // S7 - Reserved
#define KEY_S8                      8        // S8 - Increase parameter
#define KEY_S9                      9        // S9 - Decrease parameter
#define KEY_S10                     10       // S10 - Reserved
#define KEY_S11                     11       // S11 - Reserved
#define KEY_S12                     12       // S12 - Reserved
#define KEY_S13                     13       // S13 - Reserved
#define KEY_S14                     14       // S14 - Reserved
#define KEY_S15                     15       // S15 - Reserved

#define KEY_STATE_PRESSED           2        // Key pressed state threshold

/*****************************************************************************
 * Display Mode Definitions
 *****************************************************************************/
#define MODE_FREQ                   0        // Display current frequency
#define MODE_THRESHOLD              1        // Display/set threshold
#define MODE_CALIBRATION            2        // Display/set calibration
#define MODE_TIME                   3        // Display current time
#define MODE_MAX_FREQ               4        // Display maximum frequency
#define MODE_MAX_TIME               5        // Display max frequency time

#define MODE_MAX_VALUE              3        // Maximum mode value for cycling

/*****************************************************************************
 * Parameter Selection Mode
 *****************************************************************************/
#define SELECT_PARAM1               0        // Select first parameter
#define SELECT_PARAM2               1        // Select second parameter

/*****************************************************************************
 * Timer Configuration
 *****************************************************************************/
#define TIMER_TICK_1MS              1        // 1ms tick
#define TIMER_TICK_10MS             10       // 10ms tick
#define TIMER_TICK_100MS            100      // 100ms tick

/*****************************************************************************
 * LED Configuration
 *****************************************************************************/
#define LED_ALL_OFF                 0xFF     // All LEDs off
#define LED_ALL_ON                  0x00     // All LEDs on
#define LED1_MASK                   0x01     // LED1 bit mask
#define LED2_MASK                   0x02     // LED2 bit mask
#define LED_BLINK_COUNT             1        // LED blink toggle count

/*****************************************************************************
 * Display Buffer Configuration
 *****************************************************************************/
#define DISPLAY_DIGIT_COUNT         8        // Number of display digits
#define DISPLAY_CHAR_BLANK          16       // Blank character code
#define DISPLAY_CHAR_MINUS          17       // Minus sign character code
#define DISPLAY_CHAR_H              18       // 'H' character code
#define DISPLAY_CHAR_ERROR          21       // Error display character code

#endif /* __CONFIG_H__ */
