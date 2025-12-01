/*******************************************************************************
 * File: ui_manager.h
 * Description: UI management module header
 *              Handles display mode switching and digit buffer updates
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#ifndef __UI_MANAGER_H__
#define __UI_MANAGER_H__

#include "app_types.h"
#include "config.h"

/*****************************************************************************
 * Function: UI_Init
 * Description: Initialize UI state
 * Parameters:
 *   ui_state - Pointer to UI state structure
 * Returns: None
 *****************************************************************************/
void UI_Init(UIState_t *ui_state);

/*****************************************************************************
 * Function: UI_SwitchMode
 * Description: Switch to next display mode (cycles through modes)
 * Parameters:
 *   ui_state - Pointer to UI state structure
 * Returns: None
 *****************************************************************************/
void UI_SwitchMode(UIState_t *ui_state);

/*****************************************************************************
 * Function: UI_ToggleSelect
 * Description: Toggle parameter selection mode
 *              Only applicable in threshold and calibration modes
 * Parameters:
 *   ui_state - Pointer to UI state structure
 * Returns: None
 *****************************************************************************/
void UI_ToggleSelect(UIState_t *ui_state);

/*****************************************************************************
 * Function: UI_UpdateDisplay
 * Description: Update all display buffers based on current mode and data
 * Parameters:
 *   display_buf - Display buffer array
 *   ui_state    - Current UI state
 *   freq_data   - Frequency measurement data
 *   config      - System configuration
 *   rtc         - Current time from RTC [HH, MM, SS]
 *   error       - System error status
 * Returns: None
 *****************************************************************************/
void UI_UpdateDisplay(uchar display_buf[][8], UIState_t *ui_state,
                      FreqData_t *freq_data, SystemConfig_t *config,
                      uchar *rtc, SystemError_t *error);

/*****************************************************************************
 * Function: UI_GetDisplayBuffer
 * Description: Get pointer to current display buffer based on UI state
 * Parameters:
 *   display_buf - Display buffer array
 *   ui_state    - Current UI state
 * Returns: Pointer to current display buffer
 *****************************************************************************/
uchar* UI_GetDisplayBuffer(uchar display_buf[][8], UIState_t *ui_state);

/*****************************************************************************
 * Function: UI_FormatNumber
 * Description: Format a number for display with leading zero suppression
 * Parameters:
 *   buffer - Output buffer (8 bytes)
 *   value  - Value to format
 *   digits - Number of digits (max 5)
 *   offset - Starting position in buffer
 * Returns: None
 *****************************************************************************/
void UI_FormatNumber(uchar *buffer, uint value, uchar digits, uchar offset);

#endif /* __UI_MANAGER_H__ */
