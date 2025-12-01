/*******************************************************************************
 * File: dac_output.c
 * Description: DAC output control module implementation
 *              Calculates and outputs DAC value based on frequency measurement
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#include "dac_output.h"
#include "iic.h"

/*****************************************************************************
 * Function: DAC_Init
 * Description: Initialize DAC module (no specific initialization needed)
 *****************************************************************************/
void DAC_Init(void)
{
    // DAC initialization handled by I2C module
    // Output initial value
    wri_pcf8591(DAC_MIN);
}

/*****************************************************************************
 * Function: DAC_Calculate
 * Description: Calculate DAC value based on frequency with piecewise linear mapping
 *              Frequency Range:
 *              - freq <= 500:           Output = 51
 *              - 500 < freq <= threshold: Output = 51 + linear interpolation
 *              - freq > threshold:      Output = 255
 *****************************************************************************/
uchar DAC_Calculate(int freq, uint threshold)
{
    uchar dac_value;

    // Below minimum frequency
    if (freq <= FREQ_MIN)
    {
        dac_value = DAC_MIN;
    }
    // Between minimum and threshold - linear interpolation
    else if (freq <= (int)threshold)
    {
        // Calculate: 51 + (freq - 500) * (204 / (threshold - 500))
        // Range: 51 to 255
        long temp = (long)(freq - FREQ_MIN) * 204;
        temp /= (threshold - FREQ_MIN);
        dac_value = DAC_MIN + (uchar)temp;

        // Ensure within bounds
        if (dac_value > DAC_MAX)
        {
            dac_value = DAC_MAX;
        }
    }
    // Above threshold
    else
    {
        dac_value = DAC_MAX;
    }

    return dac_value;
}

/*****************************************************************************
 * Function: DAC_Output
 * Description: Main DAC output function
 *              Checks error status and calculates appropriate output
 *****************************************************************************/
void DAC_Output(FreqData_t *freq_data, SystemConfig_t *config,
                SystemError_t *error)
{
    uchar dac_value;

    // Check for error condition
    if (error->error_flag)
    {
        // Output 0 on error
        dac_value = DAC_ERROR_OUTPUT;
    }
    else
    {
        // Calculate normal DAC output
        dac_value = DAC_Calculate(freq_data->calibrated_freq, config->threshold);
    }

    // Write to DAC
    wri_pcf8591(dac_value);
}
