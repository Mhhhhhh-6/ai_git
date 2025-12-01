/*******************************************************************************
 * File: hardware.h
 * Description: Hardware driver module header
 *              Low-level hardware control (HC138, LED, display, keys, timers)
 * Platform: STC15F2K60S2
 * Date: 2025-12-02
 ******************************************************************************/

#ifndef __HARDWARE_H__
#define __HARDWARE_H__

#include <STC15F2K60S2.H>

/*****************************************************************************
 * Type Definitions
 *****************************************************************************/
typedef unsigned char uchar;
typedef unsigned int uint;

/*****************************************************************************
 * HC138 Decoder Control
 *****************************************************************************/
void HC138_select(uchar channel, uchar dat);
void Init_system(void);

/*****************************************************************************
 * Seven Segment Display (SMG)
 *****************************************************************************/
extern uchar code display[];         // Display segment code table
extern uchar xdata digbuf[][8];      // Display buffer for all modes
extern uchar xdata *digs;            // Current display buffer pointer
extern uchar xdata pos;              // Current display position
extern uchar xdata ledbuf;           // LED output buffer

void smgdis(void);

/*****************************************************************************
 * Keypad Scanning
 *****************************************************************************/
extern uchar xdata keyval;           // Current key value
extern uchar xdata keystate;         // Key state counter

void scankey(void);

/*****************************************************************************
 * Timer Module
 *****************************************************************************/
extern uchar xdata t10ms;            // 10ms tick counter
extern uint xdata t100ms;            // 100ms tick counter

void Timer1_Init(void);

#endif /* __HARDWARE_H__ */