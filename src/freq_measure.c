/*******************************************************************************
 * File: freq_measure.c
 * Description: Frequency measurement module implementation
 *              Handles NE555 frequency measurement using Timer0 counter mode
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#include "freq_measure.h"
#include "hardware.h"

/*****************************************************************************
 * Function: FreqMeasure_Init
 * Description: Initialize Timer0 for frequency counting mode
 *****************************************************************************/
void FreqMeasure_Init(void)
{
    TMOD &= 0xF0;           // Clear Timer0 mode bits
    TMOD |= 0x04;           // Set Timer0 to counter mode (external input)
    TL0 = 0x00;             // Clear Timer0 low byte
    TH0 = 0x00;             // Clear Timer0 high byte
    TF0 = 0;                // Clear Timer0 overflow flag
    TR0 = 1;                // Start Timer0
}

/*****************************************************************************
 * Function: FreqMeasure_GetRaw
 * Description: Read raw frequency value from Timer0 counter
 *              Reads counter value over 100ms period and scales to Hz
 *****************************************************************************/
uint FreqMeasure_GetRaw(void)
{
    uint count;

    TR0 = 0;                                    // Stop Timer0
    count = ((uint)TH0 << 8) | TL0;            // Read 16-bit counter value
    count *= 10;                                // Scale to Hz (100ms period)
    TH0 = 0;                                    // Clear counter high byte
    TL0 = 0;                                    // Clear counter low byte
    TR0 = 1;                                    // Restart Timer0

    return count;
}

/*****************************************************************************
 * Function: FreqMeasure_Calibrate
 * Description: Apply calibration offset to raw frequency
 *****************************************************************************/
int FreqMeasure_Calibrate(uint raw, int calibration)
{
    return (int)raw + calibration;
}

/*****************************************************************************
 * Function: FreqMeasure_RecordMax
 * Description: Record maximum frequency and timestamp
 *              Updates max frequency only if current is higher
 *****************************************************************************/
void FreqMeasure_RecordMax(FreqData_t *freq_data, uchar *rtc)
{
    // First measurement or new maximum
    if (!freq_data->first_measured)
    {
        freq_data->first_measured = 1;
        freq_data->max_freq = freq_data->calibrated_freq;
        freq_data->max_time[0] = rtc[0];  // Hour
        freq_data->max_time[1] = rtc[1];  // Minute
        freq_data->max_time[2] = rtc[2];  // Second
    }
    else if (freq_data->max_freq < (uint)freq_data->calibrated_freq)
    {
        freq_data->max_freq = freq_data->calibrated_freq;
        freq_data->max_time[0] = rtc[0];  // Hour
        freq_data->max_time[1] = rtc[1];  // Minute
        freq_data->max_time[2] = rtc[2];  // Second
    }
}

/*****************************************************************************
 * Function: FreqMeasure_Update
 * Description: Update frequency measurement data (called every 100ms)
 *              Reads raw frequency, applies calibration, records maximum
 *****************************************************************************/
void FreqMeasure_Update(FreqData_t *freq_data, SystemConfig_t *config)
{
    // Read raw frequency from counter
    freq_data->raw_freq = FreqMeasure_GetRaw();

    // Apply calibration
    freq_data->calibrated_freq = FreqMeasure_Calibrate(
        freq_data->raw_freq,
        config->calibration
    );
}

