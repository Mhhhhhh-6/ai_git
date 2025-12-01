/*******************************************************************************
 * File: main.c
 * Description: Main program for Lanqiao Cup 15th Provincial Competition
 *              NE555 frequency measurement system with threshold monitoring
 * Platform: STC15F2K60S2
 * Features:
 *   - NE555 frequency measurement (Timer0 counter mode)
 *   - DS1302 real-time clock
 *   - PCF8591 DAC output based on frequency
 *   - 7-segment display with multiple modes
 *   - Key-based parameter adjustment
 *   - LED indicators for status
 * Date: 2025-12-02
 ******************************************************************************/

#include <STC15F2K60S2.H>
#include "config.h"
#include "app_types.h"
#include "hardware.h"
#include "ds1302.h"
#include "iic.h"
#include "freq_measure.h"
#include "ui_manager.h"
#include "param_adjust.h"
#include "led_control.h"
#include "dac_output.h"

/*****************************************************************************
 * Global State Objects
 *****************************************************************************/
static FreqData_t g_freq_data = {0, 0, 0, {0, 0, 0}, 0};
static SystemConfig_t g_config = {FREQ_THRESHOLD_DEFAULT, CALIBRATION_DEFAULT};
static UIState_t g_ui_state = {MODE_FREQ, SELECT_PARAM1};
static LEDControl_t g_led = {LED_ALL_OFF, 0, 0, 0, 0};
static SystemError_t g_error = {0};

/*****************************************************************************
 * Function Prototypes
 *****************************************************************************/
static void ProcessInput(void);
static void ProcessLogic(void);
static void UpdateOutput(void);

/*****************************************************************************
 * Function: main
 * Description: Main program entry and loop
 *****************************************************************************/
void main(void)
{
    // System initialization
    Init_system();
    wri_ds1302();
    FreqMeasure_Init();
    Timer1_Init();
    UI_Init(&g_ui_state);
    LED_Init(&g_led);
    DAC_Init();

    // Main loop
    while (1)
    {
        if (t10ms >= TIMER_TICK_10MS)
        {
            t10ms = 0;

            // Three-stage processing: Input -> Logic -> Output
            ProcessInput();
            ProcessLogic();
            UpdateOutput();
        }
    }
}

/*****************************************************************************
 * Function: ProcessInput
 * Description: Handle all input operations
 *              - Key scanning
 *              - RTC reading
 *              - Frequency measurement (every 100ms)
 *****************************************************************************/
static void ProcessInput(void)
{
    // Scan keys
    scankey();

    // Read RTC
    re_ds1302();

    // Update frequency measurement every 100ms
    if (t100ms >= TIMER_TICK_100MS)
    {
        t100ms = 0;

        // Get frequency measurement
        FreqMeasure_Update(&g_freq_data, &g_config);

        // Process LED blinking
        LED_ProcessBlink(&g_led);
    }
}

/*****************************************************************************
 * Function: ProcessLogic
 * Description: Handle all business logic
 *              - Key event processing
 *              - Parameter adjustment
 *              - Error detection
 *              - Maximum frequency recording
 *              - LED status update
 *****************************************************************************/
static void ProcessLogic(void)
{
    // Only process on key press (state == 2)
    if (keystate == KEY_STATE_PRESSED)
    {
        // S4: Switch display mode
        if (keyval == KEY_S4)
        {
            UI_SwitchMode(&g_ui_state);
        }

        // S5: Toggle parameter selection
        if (keyval == KEY_S5)
        {
            UI_ToggleSelect(&g_ui_state);
        }

        // S8: Increase parameter
        if (keyval == KEY_S8)
        {
            ParamAdjust_Increase(&g_config, &g_ui_state);
        }

        // S9: Decrease parameter
        if (keyval == KEY_S9)
        {
            ParamAdjust_Decrease(&g_config, &g_ui_state);
        }
    }

    // Check for frequency error (negative after calibration)
    if (g_freq_data.calibrated_freq < 0)
    {
        g_error.error_flag = 1;
    }
    else
    {
        g_error.error_flag = 0;

        // Record maximum frequency when valid
        FreqMeasure_RecordMax(&g_freq_data, RTC);
    }

    // Update LED states
    LED_Update(&g_led, &g_freq_data, &g_config, &g_ui_state, &g_error);
}

/*****************************************************************************
 * Function: UpdateOutput
 * Description: Handle all output operations
 *              - Display buffer update
 *              - DAC output
 *              - LED output
 *****************************************************************************/
static void UpdateOutput(void)
{
    // Update all display buffers
    UI_UpdateDisplay(digbuf, &g_ui_state, &g_freq_data,
                     &g_config, RTC, &g_error);

    // Set current display buffer pointer
    digs = UI_GetDisplayBuffer(digbuf, &g_ui_state);

    // Update DAC output
    DAC_Output(&g_freq_data, &g_config, &g_error);

    // Update LED output (hardware interrupt handles actual output)
    ledbuf = g_led.buffer;
}
