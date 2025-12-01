/*******************************************************************************
 * File: param_adjust.h
 * Description: Parameter adjustment module header
 *              Handles threshold and calibration value adjustment with validation
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#ifndef __PARAM_ADJUST_H__
#define __PARAM_ADJUST_H__

#include "app_types.h"
#include "config.h"

/*****************************************************************************
 * Function: ParamAdjust_Increase
 * Description: Increase current parameter based on UI mode
 * Parameters:
 *   config   - Pointer to system configuration
 *   ui_state - Pointer to UI state
 * Returns: None
 *****************************************************************************/
void ParamAdjust_Increase(SystemConfig_t *config, UIState_t *ui_state);

/*****************************************************************************
 * Function: ParamAdjust_Decrease
 * Description: Decrease current parameter based on UI mode
 * Parameters:
 *   config   - Pointer to system configuration
 *   ui_state - Pointer to UI state
 * Returns: None
 *****************************************************************************/
void ParamAdjust_Decrease(SystemConfig_t *config, UIState_t *ui_state);

/*****************************************************************************
 * Function: ParamAdjust_ValidateThreshold
 * Description: Validate threshold value within allowed range
 * Parameters:
 *   threshold - Threshold value to validate
 * Returns: 1 if valid, 0 if invalid
 *****************************************************************************/
uchar ParamAdjust_ValidateThreshold(uint threshold);

/*****************************************************************************
 * Function: ParamAdjust_ValidateCalibration
 * Description: Validate calibration value within allowed range
 * Parameters:
 *   calibration - Calibration value to validate
 * Returns: 1 if valid, 0 if invalid
 *****************************************************************************/
uchar ParamAdjust_ValidateCalibration(int calibration);

#endif /* __PARAM_ADJUST_H__ */
