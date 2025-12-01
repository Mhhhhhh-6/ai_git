/*******************************************************************************
 * File: param_adjust.c
 * Description: Parameter adjustment module implementation
 *              Handles threshold and calibration value adjustment with bounds checking
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#include "param_adjust.h"

/*****************************************************************************
 * Function: ParamAdjust_ValidateThreshold
 * Description: Check if threshold value is within valid range
 *****************************************************************************/
uchar ParamAdjust_ValidateThreshold(uint threshold)
{
    return (threshold >= FREQ_THRESHOLD_MIN && threshold <= FREQ_THRESHOLD_MAX);
}

/*****************************************************************************
 * Function: ParamAdjust_ValidateCalibration
 * Description: Check if calibration value is within valid range
 *****************************************************************************/
uchar ParamAdjust_ValidateCalibration(int calibration)
{
    return (calibration >= CALIBRATION_MIN && calibration <= CALIBRATION_MAX);
}

/*****************************************************************************
 * Function: ParamAdjust_Increase
 * Description: Increase parameter based on current mode and selection
 *              - Mode 1, Select 0: Increase threshold
 *              - Mode 1, Select 1: Increase calibration
 *****************************************************************************/
void ParamAdjust_Increase(SystemConfig_t *config, UIState_t *ui_state)
{
    // Only adjust in threshold mode
    if (ui_state->display_mode != MODE_THRESHOLD)
    {
        return;
    }

    if (ui_state->select_mode == SELECT_PARAM1)
    {
        // Increase threshold
        uint new_threshold = config->threshold + FREQ_THRESHOLD_STEP;
        if (ParamAdjust_ValidateThreshold(new_threshold))
        {
            config->threshold = new_threshold;
        }
    }
    else if (ui_state->select_mode == SELECT_PARAM2)
    {
        // Increase calibration
        int new_calibration = config->calibration + CALIBRATION_STEP;
        if (ParamAdjust_ValidateCalibration(new_calibration))
        {
            config->calibration = new_calibration;
        }
    }
}

/*****************************************************************************
 * Function: ParamAdjust_Decrease
 * Description: Decrease parameter based on current mode and selection
 *              - Mode 1, Select 0: Decrease threshold
 *              - Mode 1, Select 1: Decrease calibration
 *****************************************************************************/
void ParamAdjust_Decrease(SystemConfig_t *config, UIState_t *ui_state)
{
    // Only adjust in threshold mode
    if (ui_state->display_mode != MODE_THRESHOLD)
    {
        return;
    }

    if (ui_state->select_mode == SELECT_PARAM1)
    {
        // Decrease threshold
        if (config->threshold >= FREQ_THRESHOLD_MIN + FREQ_THRESHOLD_STEP)
        {
            config->threshold -= FREQ_THRESHOLD_STEP;
        }
    }
    else if (ui_state->select_mode == SELECT_PARAM2)
    {
        // Decrease calibration
        int new_calibration = config->calibration - CALIBRATION_STEP;
        if (ParamAdjust_ValidateCalibration(new_calibration))
        {
            config->calibration = new_calibration;
        }
    }
}
