/*
 *  I2C TOUCH Control Header
 *
 *  Created on: Jan 5, 2021
 *
 *  Author: Coskun ERGAN
 */

#ifndef __I2C_TOUCH_H
#define __I2C_TOUCH_H

#include "USER_PROGRAM.H"

#define TOUCH_BACKLIGHT_ON  0xAA
#define TOUCH_BACKLIGHT_OFF  0x55

unsigned int i2cTouchKey_GetRight(void);
unsigned int i2cTouchKey_GetLeft(void);
void i2cTouchKey_Write(uint8_t write_byte);

#endif