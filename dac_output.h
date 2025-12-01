/*******************************************************************************
 * File: dac_output.h
 * Description: DAC output control module header
 *              Handles PCF8591 DAC output based on frequency
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#ifndef __DAC_OUTPUT_H__
#define __DAC_OUTPUT_H__

#include "app_types.h"
#include "config.h"

/*****************************************************************************
 * Function: DAC_Init
 * Description: Initialize DAC module
 * Parameters: None
 * Returns: None
 *****************************************************************************/
void DAC_Init(void);

/*****************************************************************************
 * Function: DAC_Output
 * Description: Calculate and output DAC value based on frequency
 *              Output mapping:
 *              - freq <= 500Hz:           DAC = 51
 *              - 500Hz < freq <= threshold: DAC = 51-204 (linear)
 *              - freq > threshold:        DAC = 255
 *              - Error condition:         DAC = 0
 * Parameters:
 *   freq_data - Pointer to frequency data
 *   config    - Pointer to system configuration
 *   error     - Pointer to error status
 * Returns: None
 *****************************************************************************/
void DAC_Output(FreqData_t *freq_data, SystemConfig_t *config,
                SystemError_t *error);

/*****************************************************************************
 * Function: DAC_Calculate
 * Description: Calculate DAC value for given frequency
 * Parameters:
 *   freq      - Calibrated frequency value
 *   threshold - Frequency threshold
 * Returns: DAC output value (0-255)
 *****************************************************************************/
uchar DAC_Calculate(int freq, uint threshold);

#endif /* __DAC_OUTPUT_H__ */
