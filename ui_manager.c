/*******************************************************************************
 * File: ui_manager.c
 * Description: UI management module implementation
 *              Handles display mode switching and updates display buffers
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#include "ui_manager.h"
#include "hardware.h"

/*****************************************************************************
 * Function: UI_Init
 * Description: Initialize UI state to default values
 *****************************************************************************/
void UI_Init(UIState_t *ui_state)
{
    ui_state->display_mode = MODE_FREQ;
    ui_state->select_mode = SELECT_PARAM1;
}

/*****************************************************************************
 * Function: UI_SwitchMode
 * Description: Switch to next display mode, cycles back to 0 after max
 *****************************************************************************/
void UI_SwitchMode(UIState_t *ui_state)
{
    if (++ui_state->display_mode > MODE_MAX_VALUE)
    {
        ui_state->display_mode = MODE_FREQ;
    }
}

/*****************************************************************************
 * Function: UI_ToggleSelect
 * Description: Toggle parameter selection in threshold/calibration modes
 *****************************************************************************/
void UI_ToggleSelect(UIState_t *ui_state)
{
    // Only toggle in threshold or calibration mode
    if (ui_state->display_mode == MODE_THRESHOLD ||
        ui_state->display_mode == MODE_CALIBRATION)
    {
        ui_state->select_mode ^= 1;
    }
}

/*****************************************************************************
 * Function: UI_FormatNumber
 * Description: Format number with leading zero suppression
 *              Example: 1234 -> [16, 16, 1, 2, 3, 4, ...] (16 = blank)
 *****************************************************************************/
void UI_FormatNumber(uchar *buffer, uint value, uchar digits, uchar offset)
{
    uchar i;
    uchar suppress_zero = 1;
    uint divisor = 10000;

    for (i = 0; i < 5; i++)
    {
        uchar digit = (value / divisor) % 10;

        if (i < (5 - digits))
        {
            buffer[offset + i] = DISPLAY_CHAR_BLANK;
        }
        else
        {
            if (digit == 0 && suppress_zero && i < 4)
            {
                buffer[offset + i] = DISPLAY_CHAR_BLANK;
            }
            else
            {
                buffer[offset + i] = digit;
                suppress_zero = 0;
            }
        }
        divisor /= 10;
    }
}

/*****************************************************************************
 * Function: UI_UpdateFrequencyDisplay
 * Description: Update frequency display buffer (Mode 0)
 *****************************************************************************/
static void UI_UpdateFrequencyDisplay(uchar *buffer, FreqData_t *freq_data,
                                      SystemError_t *error)
{
    if (!error->error_flag)
    {
        // Display frequency value
        buffer[7] = freq_data->calibrated_freq % 10;
        buffer[6] = freq_data->calibrated_freq / 10 ?
                    freq_data->calibrated_freq / 10 % 10 : DISPLAY_CHAR_BLANK;
        buffer[5] = freq_data->calibrated_freq / 100 ?
                    freq_data->calibrated_freq / 100 % 10 : DISPLAY_CHAR_BLANK;
        buffer[4] = freq_data->calibrated_freq / 1000 ?
                    freq_data->calibrated_freq / 1000 % 10 : DISPLAY_CHAR_BLANK;
        buffer[3] = freq_data->calibrated_freq / 10000 ?
                    freq_data->calibrated_freq / 10000 % 10 : DISPLAY_CHAR_BLANK;
    }
    else
    {
        // Display error
        buffer[7] = DISPLAY_CHAR_ERROR;
        buffer[6] = DISPLAY_CHAR_ERROR;
        buffer[5] = DISPLAY_CHAR_BLANK;
        buffer[4] = DISPLAY_CHAR_BLANK;
        buffer[3] = DISPLAY_CHAR_BLANK;
    }

    // Fixed prefix for frequency display
    buffer[2] = DISPLAY_CHAR_BLANK;
    buffer[1] = DISPLAY_CHAR_BLANK;
    buffer[0] = 15;  // 'F' character
}

/*****************************************************************************
 * Function: UI_UpdateThresholdDisplay
 * Description: Update threshold display buffer (Mode 1)
 *****************************************************************************/
static void UI_UpdateThresholdDisplay(uchar *buffer, SystemConfig_t *config)
{
    // Display threshold value
    buffer[7] = config->threshold % 10;
    buffer[6] = config->threshold / 10 ?
                config->threshold / 10 % 10 : DISPLAY_CHAR_BLANK;
    buffer[5] = config->threshold / 100 ?
                config->threshold / 100 % 10 : DISPLAY_CHAR_BLANK;
    buffer[4] = config->threshold / 1000 ?
                config->threshold / 1000 % 10 : DISPLAY_CHAR_BLANK;
    buffer[3] = config->threshold / 10000 ?
                config->threshold / 10000 % 10 : DISPLAY_CHAR_BLANK;

    // Fixed prefix: "C1"
    buffer[2] = DISPLAY_CHAR_BLANK;
    buffer[1] = 1;
    buffer[0] = 24;  // 'C' character (custom)
}

/*****************************************************************************
 * Function: UI_UpdateCalibrationDisplay
 * Description: Update calibration display buffer (Mode 2)
 *****************************************************************************/
static void UI_UpdateCalibrationDisplay(uchar *buffer, SystemConfig_t *config)
{
    int abs_cal;

    // Handle negative calibration
    if (config->calibration >= 0)
    {
        abs_cal = config->calibration;
        buffer[4] = DISPLAY_CHAR_BLANK;
    }
    else
    {
        abs_cal = -config->calibration;
        buffer[4] = DISPLAY_CHAR_MINUS;
    }

    // Display calibration value
    buffer[7] = abs_cal % 10;
    buffer[6] = abs_cal / 10 ? abs_cal / 10 % 10 : DISPLAY_CHAR_BLANK;
    buffer[5] = abs_cal / 100 ? abs_cal / 100 % 10 : DISPLAY_CHAR_BLANK;

    // Fixed prefix: "C2"
    buffer[3] = DISPLAY_CHAR_BLANK;
    buffer[2] = DISPLAY_CHAR_BLANK;
    buffer[1] = 2;
    buffer[0] = 24;  // 'C' character
}

/*****************************************************************************
 * Function: UI_UpdateTimeDisplay
 * Description: Update time display buffer (Mode 3)
 *****************************************************************************/
static void UI_UpdateTimeDisplay(uchar *buffer, uchar *rtc)
{
    // Display time in HH-MM-SS format
    buffer[7] = rtc[2] % 0x10;          // Second ones
    buffer[6] = rtc[2] / 0x10;          // Second tens
    buffer[5] = DISPLAY_CHAR_MINUS;     // Separator
    buffer[4] = rtc[1] % 0x10;          // Minute ones
    buffer[3] = rtc[1] / 0x10;          // Minute tens
    buffer[2] = DISPLAY_CHAR_MINUS;     // Separator
    buffer[1] = rtc[0] % 0x10;          // Hour ones
    buffer[0] = rtc[0] / 0x10;          // Hour tens
}

/*****************************************************************************
 * Function: UI_UpdateMaxFreqDisplay
 * Description: Update maximum frequency display buffer (Mode 4)
 *****************************************************************************/
static void UI_UpdateMaxFreqDisplay(uchar *buffer, FreqData_t *freq_data)
{
    if (freq_data->first_measured)
    {
        buffer[7] = freq_data->max_freq % 10;
        buffer[6] = freq_data->max_freq / 10 ?
                    freq_data->max_freq / 10 % 10 : DISPLAY_CHAR_BLANK;
        buffer[5] = freq_data->max_freq / 100 ?
                    freq_data->max_freq / 100 % 10 : DISPLAY_CHAR_BLANK;
        buffer[4] = freq_data->max_freq / 1000 ?
                    freq_data->max_freq / 1000 % 10 : DISPLAY_CHAR_BLANK;
        buffer[3] = freq_data->max_freq / 10000 ?
                    freq_data->max_freq / 10000 % 10 : DISPLAY_CHAR_BLANK;
    }
    else
    {
        buffer[7] = 0;
        buffer[6] = DISPLAY_CHAR_BLANK;
        buffer[5] = DISPLAY_CHAR_BLANK;
        buffer[4] = DISPLAY_CHAR_BLANK;
        buffer[3] = DISPLAY_CHAR_BLANK;
    }

    // Fixed prefix: "HF"
    buffer[2] = DISPLAY_CHAR_BLANK;
    buffer[1] = 15;  // 'F'
    buffer[0] = DISPLAY_CHAR_H;
}

/*****************************************************************************
 * Function: UI_UpdateMaxTimeDisplay
 * Description: Update maximum frequency time display buffer (Mode 5)
 *****************************************************************************/
static void UI_UpdateMaxTimeDisplay(uchar *buffer, FreqData_t *freq_data)
{
    if (freq_data->first_measured)
    {
        buffer[7] = freq_data->max_time[2] % 0x10;  // Second ones
        buffer[6] = freq_data->max_time[2] / 0x10;  // Second tens
        buffer[5] = freq_data->max_time[1] % 0x10;  // Minute ones
        buffer[4] = freq_data->max_time[1] / 0x10;  // Minute tens
        buffer[3] = freq_data->max_time[0] % 0x10;  // Hour ones
        buffer[2] = freq_data->max_time[0] / 0x10;  // Hour tens
    }
    else
    {
        buffer[7] = 0;
        buffer[6] = 0;
        buffer[5] = 0;
        buffer[4] = 0;
        buffer[3] = 0;
        buffer[2] = 0;
    }

    // Fixed prefix: "Ht"
    buffer[1] = 10;  // 't'
    buffer[0] = DISPLAY_CHAR_H;
}

/*****************************************************************************
 * Function: UI_UpdateDisplay
 * Description: Main function to update all display buffers
 *****************************************************************************/
void UI_UpdateDisplay(uchar display_buf[][8], UIState_t *ui_state,
                      FreqData_t *freq_data, SystemConfig_t *config,
                      uchar *rtc, SystemError_t *error)
{
    // Update buffer for each mode
    UI_UpdateFrequencyDisplay(display_buf[0], freq_data, error);
    UI_UpdateThresholdDisplay(display_buf[1], config);
    UI_UpdateCalibrationDisplay(display_buf[2], config);
    UI_UpdateTimeDisplay(display_buf[3], rtc);
    UI_UpdateMaxFreqDisplay(display_buf[4], freq_data);
    UI_UpdateMaxTimeDisplay(display_buf[5], freq_data);
}

/*****************************************************************************
 * Function: UI_GetDisplayBuffer
 * Description: Get current display buffer based on mode and selection
 *****************************************************************************/
uchar* UI_GetDisplayBuffer(uchar display_buf[][8], UIState_t *ui_state)
{
    uchar index;

    if (ui_state->display_mode <= MODE_THRESHOLD)
    {
        index = ui_state->display_mode + ui_state->select_mode;
    }
    else
    {
        index = ui_state->display_mode + ui_state->select_mode + 1;
    }

    return display_buf[index];
}
