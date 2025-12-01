/*******************************************************************************
 * File: led_control.c
 * Description: LED control module implementation
 *              Manages LED states including blinking patterns
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#include "led_control.h"

/*****************************************************************************
 * Function: LED_Init
 * Description: Initialize LED control with all LEDs off
 *****************************************************************************/
void LED_Init(LEDControl_t *led)
{
    led->buffer = LED_ALL_OFF;
    led->led1_enable = 0;
    led->led2_enable = 0;
    led->count1 = 0;
    led->count2 = 0;
}

/*****************************************************************************
 * Function: LED_SetBlink
 * Description: Enable or disable blinking for specified LED
 *****************************************************************************/
void LED_SetBlink(LEDControl_t *led, uchar led_num, uchar enable)
{
    if (led_num == 1)
    {
        led->led1_enable = enable;
        if (!enable)
        {
            led->buffer |= LED1_MASK;  // Turn off LED1
            led->count1 = 0;
        }
    }
    else if (led_num == 2)
    {
        led->led2_enable = enable;
        if (!enable)
        {
            led->buffer |= LED2_MASK;  // Turn off LED2
            led->count2 = 0;
        }
    }
}

/*****************************************************************************
 * Function: LED_ProcessBlink
 * Description: Toggle LEDs based on blink counters
 *              Called every 100ms to achieve 1Hz blink rate (500ms period)
 *****************************************************************************/
void LED_ProcessBlink(LEDControl_t *led)
{
    // Process LED1 blinking
    if (led->led1_enable)
    {
        if (++led->count1 > LED_BLINK_COUNT)
        {
            led->count1 = 0;
            led->buffer ^= LED1_MASK;  // Toggle LED1
        }
    }
    else
    {
        led->buffer |= LED1_MASK;  // Keep LED1 off
    }

    // Process LED2 blinking
    if (led->led2_enable)
    {
        if (++led->count2 > LED_BLINK_COUNT)
        {
            led->count2 = 0;
            led->buffer ^= LED2_MASK;  // Toggle LED2
        }
    }
    else
    {
        led->buffer |= LED2_MASK;  // Keep LED2 off
    }
}

/*****************************************************************************
 * Function: LED_Update
 * Description: Update LED states based on system conditions
 *              LED1: Blinks when in frequency display mode
 *              LED2: Blinks when frequency exceeds threshold (off on error)
 *****************************************************************************/
void LED_Update(LEDControl_t *led, FreqData_t *freq_data,
                SystemConfig_t *config, UIState_t *ui_state,
                SystemError_t *error)
{
    // LED1: Blink in frequency display mode
    if (ui_state->display_mode == MODE_FREQ)
    {
        LED_SetBlink(led, 1, 1);
    }
    else
    {
        LED_SetBlink(led, 1, 0);
    }

    // LED2: Handle error state and threshold comparison
    if (error->error_flag)
    {
        // Turn off LED2 on error
        led->buffer &= ~LED2_MASK;
        LED_SetBlink(led, 2, 0);
    }
    else
    {
        // Blink if frequency exceeds threshold
        if ((uint)freq_data->calibrated_freq > config->threshold)
        {
            LED_SetBlink(led, 2, 1);
        }
        else
        {
            LED_SetBlink(led, 2, 0);
        }
    }
}
