/*******************************************************************************
 * File: freq_measure.h
 * Description: Frequency measurement module header
 *              Handles NE555 frequency measurement using Timer0
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#ifndef __FREQ_MEASURE_H__
#define __FREQ_MEASURE_H__

#include "app_types.h"
#include "config.h"

/*****************************************************************************
 * Function: FreqMeasure_Init
 * Description: Initialize Timer0 for frequency counting mode
 * Parameters: None
 * Returns: None
 *****************************************************************************/
void FreqMeasure_Init(void);

/*****************************************************************************
 * Function: FreqMeasure_Update
 * Description: Update frequency measurement data (called every 100ms)
 * Parameters:
 *   freq_data - Pointer to frequency data structure
 *   config    - Pointer to system configuration
 * Returns: None
 *****************************************************************************/
void FreqMeasure_Update(FreqData_t *freq_data, SystemConfig_t *config);

/*****************************************************************************
 * Function: FreqMeasure_GetRaw
 * Description: Read raw frequency value from Timer0 counter
 * Parameters: None
 * Returns: Raw frequency value in Hz
 *****************************************************************************/
uint FreqMeasure_GetRaw(void);

/*****************************************************************************
 * Function: FreqMeasure_Calibrate
 * Description: Apply calibration offset to raw frequency
 * Parameters:
 *   raw         - Raw frequency value
 *   calibration - Calibration offset
 * Returns: Calibrated frequency value
 *****************************************************************************/
int FreqMeasure_Calibrate(uint raw, int calibration);

/*****************************************************************************
 * Function: FreqMeasure_RecordMax
 * Description: Record maximum frequency and timestamp
 * Parameters:
 *   freq_data - Pointer to frequency data structure
 *   rtc       - Pointer to RTC time array [HH, MM, SS]
 * Returns: None
 *****************************************************************************/
void FreqMeasure_RecordMax(FreqData_t *freq_data, uchar *rtc);

#endif /* __FREQ_MEASURE_H__ */
