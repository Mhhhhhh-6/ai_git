/*******************************************************************************
 * File: hardware.c
 * Description: Hardware driver module implementation
 *              Low-level hardware control functions
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#include "hardware.h"

/*****************************************************************************
 * Global Variables
 *****************************************************************************/
uchar xdata ledbuf = 0xff;           // LED buffer (0=ON, 1=OFF)

/*****************************************************************************
 * HC138 Decoder Control
 *****************************************************************************/
void HC138_select(uchar channel, uchar dat)
{
    P0 = dat;
    P2 = (P2 & 0x1f) | (channel << 5);
    P2 &= 0x1f;
}

void Init_system(void)
{
    P2 = 0;
    HC138_select(4, 0xff);  // Turn off all LEDs
    HC138_select(5, 0);     // Clear display latch
}

/*****************************************************************************
 * Seven Segment Display
 *****************************************************************************/
// Standard 7-segment display codes
uchar code display[] = {
    // 0     1     2     3     4     5     6     7     8     9     A     B     C     D     E     F
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x77, 0x7C, 0x39, 0x5E, 0x79, 0x71,
    // blank  -     H     J     K     L     N     o     P     U     t     G     Q     r     M     y
    0x00, 0x40, 0x76, 0x1E, 0x70, 0x38, 0x37, 0x5C, 0x73, 0x3E, 0x78, 0x3d, 0x67, 0x50, 0x37, 0x6e,
    // 0.    1.    2.    3.    4.    5.    6.    7.    8.    9.    -1
    0xBF, 0x86, 0xDB, 0xCF, 0xE6, 0xED, 0xFD, 0x87, 0xFF, 0xEF, 0x46
};
// Display buffer for all modes [mode][digit]
uchar xdata digbuf[][8] = {
    {15, 16, 16, 16, 16, 16, 16, 16},  // Mode 0: Frequency display
    {24,  1, 16, 16, 16, 16, 16, 16},  // Mode 1: Threshold setting
    {24,  2, 16, 16, 16, 16, 16, 16},  // Mode 2: Calibration setting
    {16, 16, 17, 16, 16, 17, 16, 16},  // Mode 3: Time display
    {18, 15, 16, 16, 16, 16, 16, 16},  // Mode 4: Max frequency
    {18, 10, 16, 16, 16, 16, 16, 16},  // Mode 5: Max frequency time
};

uchar xdata *digs = digbuf[0];
uchar xdata pos = 0;

void smgdis(void)
{
    HC138_select(7, 0xff);                      // Turn off segments
    HC138_select(6, 1 << pos);                  // Select digit position
    HC138_select(7, ~(display[digs[pos++]]));  // Display segment pattern
    pos &= 7;                                   // Wrap position (0-7)
}

/*****************************************************************************
 * Keypad Scanning
 *****************************************************************************/
uchar xdata keyval = 0;
uchar xdata keystate = 0;

void scankey(void)
{
    uint xdata temp;

    // Scan row 1
    P44 = 0;
    P42 = P35 = 1;
    temp = P3 & 0x0f;

    // Scan row 2
    P42 = 0;
    P44 = P35 = 1;
    temp = (temp << 4) | (P3 & 0x0f);

    // Scan row 3
    P35 = 0;
    P44 = P42 = 1;
    temp = (temp << 4) | (P3 & 0x0f);

    // Scan row 4
    temp = (temp << 4) | (P3 & 0x0f);

    // Check if any key pressed
    if (~temp)
    {
        keystate++;
        switch (~temp)
        {
            case 0x8000: keyval = 4; break;   // S4
            case 0x4000: keyval = 5; break;   // S5
            case 0x2000: keyval = 6; break;   // S6
            case 0x1000: keyval = 7; break;   // S7

            case 0x0800: keyval = 8; break;   // S8
            case 0x0400: keyval = 9; break;   // S9
            case 0x0200: keyval = 10; break;  // S10
            case 0x0100: keyval = 11; break;  // S11

            case 0x0080: keyval = 12; break;  // S12
            case 0x0040: keyval = 13; break;  // S13
            case 0x0020: keyval = 14; break;  // S14
            case 0x0010: keyval = 15; break;  // S15
        }
    }
    else
    {
        keyval = 0;
        keystate = 0;
    }
}

/*****************************************************************************
 * Timer1 - 1ms System Tick
 *****************************************************************************/
uchar xdata t10ms = 0;
uint xdata t100ms = 0;

void Timer1_Init(void)
{
    AUXR |= 0x40;      // Timer1 in 1T mode
    TMOD &= 0x0F;      // Clear Timer1 mode bits
    TL1 = 0x20;        // Set initial value for 1ms @ 12MHz
    TH1 = 0xD1;        // Set initial value for 1ms @ 12MHz
    TF1 = 0;           // Clear Timer1 flag
    TR1 = 1;           // Start Timer1
    ET1 = 1;           // Enable Timer1 interrupt
    EA = 1;            // Enable global interrupts
}

/*****************************************************************************
 * Timer1 Interrupt Service Routine
 * Called every 1ms for LED refresh and display scanning
 *****************************************************************************/
void Timer1_Isr(void) interrupt 3
{
    HC138_select(4, ledbuf);  // Update LED output
    smgdis();                  // Scan next display digit
    t10ms++;                   // Increment 10ms counter
    t100ms++;                  // Increment 100ms counter
}
