/*******************************************************************************
 * File: app_types.h
 * Description: Application data types and structures for Lanqiao Cup project
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#ifndef __APP_TYPES_H__
#define __APP_TYPES_H__

#include <STC15F2K60S2.H>
#include "hardware.h"

/*****************************************************************************
 * Frequency Measurement Data Structure
 * Contains all data related to frequency measurement and recording
 *****************************************************************************/
typedef struct {
    uint raw_freq;              // Raw frequency value from counter (Hz)
    int calibrated_freq;        // Calibrated frequency (raw + calibration)
    uint max_freq;              // Maximum frequency recorded
    uchar max_time[3];          // Time when max frequency occurred [HH, MM, SS]
    uchar first_measured;       // Flag: first valid measurement taken
} FreqData_t;

/*****************************************************************************
 * System Configuration Structure
 * Contains user-configurable system parameters
 *****************************************************************************/
typedef struct {
    uint threshold;             // Frequency threshold for comparison (Hz)
    int calibration;            // Calibration offset value (Hz)
} SystemConfig_t;

/*****************************************************************************
 * UI State Structure
 * Contains current user interface state
 *****************************************************************************/
typedef struct {
    uchar display_mode;         // Current display mode (0-3)
    uchar select_mode;          // Parameter selection mode (0-1)
} UIState_t;

/*****************************************************************************
 * LED Control Structure
 * Contains LED state and control data
 *****************************************************************************/
typedef struct {
    uchar buffer;               // LED output buffer (0=ON, 1=OFF)
    uchar led1_enable;          // LED1 blink enable flag
    uchar led2_enable;          // LED2 blink enable flag
    uchar count1;               // LED1 blink counter
    uchar count2;               // LED2 blink counter
} LEDControl_t;

/*****************************************************************************
 * System Error Structure
 * Contains system error flags and status
 *****************************************************************************/
typedef struct {
    uchar error_flag;           // General error flag (1=error, 0=normal)
} SystemError_t;

#endif /* __APP_TYPES_H__ */
