/*******************************************************************************
 * File: led_control.h
 * Description: LED control module header
 *              Handles LED state and blinking control
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#ifndef __LED_CONTROL_H__
#define __LED_CONTROL_H__

#include "app_types.h"
#include "config.h"

/*****************************************************************************
 * Function: LED_Init
 * Description: Initialize LED control structure
 * Parameters:
 *   led - Pointer to LED control structure
 * Returns: None
 *****************************************************************************/
void LED_Init(LEDControl_t *led);

/*****************************************************************************
 * Function: LED_Update
 * Description: Update LED states based on system status (called every 100ms)
 *              LED1: Blinks in frequency display mode
 *              LED2: Blinks when frequency exceeds threshold
 * Parameters:
 *   led       - Pointer to LED control structure
 *   freq_data - Pointer to frequency data
 *   config    - Pointer to system configuration
 *   ui_state  - Pointer to UI state
 *   error     - Pointer to error status
 * Returns: None
 *****************************************************************************/
void LED_Update(LEDControl_t *led, FreqData_t *freq_data,
                SystemConfig_t *config, UIState_t *ui_state,
                SystemError_t *error);

/*****************************************************************************
 * Function: LED_SetBlink
 * Description: Enable or disable LED blinking
 * Parameters:
 *   led     - Pointer to LED control structure
 *   led_num - LED number (1 or 2)
 *   enable  - 1 to enable blinking, 0 to disable
 * Returns: None
 *****************************************************************************/
void LED_SetBlink(LEDControl_t *led, uchar led_num, uchar enable);

/*****************************************************************************
 * Function: LED_ProcessBlink
 * Description: Process LED blinking (toggle based on counter)
 *              Should be called every 100ms for 1Hz blink rate
 * Parameters:
 *   led - Pointer to LED control structure
 * Returns: None
 *****************************************************************************/
void LED_ProcessBlink(LEDControl_t *led);

#endif /* __LED_CONTROL_H__ */
