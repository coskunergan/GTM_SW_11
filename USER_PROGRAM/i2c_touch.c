/*
 *  I2C TOUCH Control Library
 *
 *  Created on: Jan 5, 2021
 *
 *  Author: Coskun ERGAN
 */

#include "i2c_touch.h"

#define     SDA_L         _pb0
#define     SCL_L         _pb1
#define     SDA_L_INPUT()   _pbc0=1
#define     SDA_L_OUTPUT()   _pbc0=0

#define     SDA_R       _pf5
#define     SCL_R       _pf3
#define     SDA_R_INPUT()   _pfc5=1
#define     SDA_R_OUTPUT()   _pfc5=0

#define     COMMON_SDA  SDA_R=SDA_L
#define     COMMON_SCL  SCL_R=SCL_L
#define     COMMON_SDA_INPUT()   SDA_R_INPUT();SDA_L_INPUT();
#define     COMMON_SDA_OUTPUT()  SDA_R_OUTPUT();SDA_L_OUTPUT();

#define     CON_ADDR    0x81

/****************************************************************************/
void DelayI2C(void)
{
    _nop();
    _nop();
    _nop();
}
/****************************************************************************/
void i2cTouchKey_Write(unsigned char write_byte)
{
    uint8_t    addr = CON_ADDR & 0xFE;
    uint8_t    bitnum;

    COMMON_SDA_OUTPUT();
    COMMON_SCL = 0;
    COMMON_SDA = 1;
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SDA = 0;
    DelayI2C();
    COMMON_SCL = 0;
    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        if(addr & 0x80)
        {
            COMMON_SDA = 1;
        }
        else
        {
            COMMON_SDA = 0;
        }
        DelayI2C();
        COMMON_SCL = 1;
        addr <<= 1;
        DelayI2C();
        COMMON_SCL = 0;
    }
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SCL = 0;
    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        if(write_byte & 0x80)
        {
            COMMON_SDA = 1;
        }
        else
        {
            COMMON_SDA = 0;
        }
        DelayI2C();
        COMMON_SCL = 1;
        DelayI2C();
        write_byte <<= 1;
        COMMON_SCL = 0;
    }
    DelayI2C();
    COMMON_SCL = 1;
    DelayI2C();
    COMMON_SCL = 0;
    DelayI2C();
    COMMON_SDA_INPUT();
}
/****************************************************************************/
uint16_t i2cTouchKey_GetLeft(void)
{
    uint8_t  addr = CON_ADDR;
    uint8_t  bitnum;
    uint8_t  temp1, temp2;

    temp1 = temp2 = 0;

    SDA_L_OUTPUT();
    SCL_L = 0;
    DelayI2C();
    SDA_L = 1;
    DelayI2C();
    SCL_L = 1;
    DelayI2C();
    SDA_L = 0;
    DelayI2C();
    SCL_L = 0;

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        if(addr & 0x80)
        {
            SDA_L = 1;
        }
        else
        {
            SDA_L = 0;
        }
        DelayI2C();
        SCL_L = 1;
        addr <<= 1;
        DelayI2C();
        SCL_L = 0;
    }

    DelayI2C();
    SDA_L_INPUT();
    SCL_L = 1;
    DelayI2C();

    if(SDA_L)
    {
        return(0);
    }
    DelayI2C();
    SCL_L = 0;
    DelayI2C();
    DelayI2C();
    DelayI2C();
    DelayI2C();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        SCL_L = 1;
        DelayI2C();
        temp1 <<= 1;
        if(!SDA_L)
        {
            temp1 |= 1;
        }
        SCL_L = 0;
        DelayI2C();
    }

    SDA_L_OUTPUT();
    SDA_L = 0;
    DelayI2C();
    SCL_L = 1;
    DelayI2C();
    DelayI2C();
    DelayI2C();
    SCL_L = 0;
    DelayI2C();
    SDA_L_INPUT();
    DelayI2C();
    DelayI2C();
    DelayI2C();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        SCL_L = 1;
        DelayI2C();
        temp2 <<= 1;
        if(!SDA_L)
        {
            temp2 |= 1;
        }
        SCL_L = 0;
        DelayI2C();
    }
    return ((uint16_t)temp1 | (temp2 << 8));
}
/****************************************************************************/
uint16_t i2cTouchKey_GetRight(void)
{
    uint8_t  addr = CON_ADDR;
    uint8_t  bitnum;
    uint8_t  temp1, temp2;

    temp1 = temp2 = 0;

    SDA_R_OUTPUT();
    SCL_R = 0;
    DelayI2C();
    SDA_R = 1;
    DelayI2C();
    SCL_R = 1;
    DelayI2C();
    SDA_R = 0;
    DelayI2C();
    SCL_R = 0;

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        if(addr & 0x80)
        {
            SDA_R = 1;
        }
        else
        {
            SDA_R = 0;
        }
        DelayI2C();
        SCL_R = 1;
        addr <<= 1;
        DelayI2C();
        SCL_R = 0;
    }

    DelayI2C();
    SDA_R_INPUT();
    SCL_R = 1;
    DelayI2C();
    if(SDA_R)
    {
        return(0);
    }
    DelayI2C();
    SCL_R = 0;
    DelayI2C();
    DelayI2C();
    DelayI2C();
    DelayI2C();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        SCL_R = 1;
        DelayI2C();
        temp1 <<= 1;
        if(!SDA_R)
        {
            temp1 |= 1;
        }
        SCL_R = 0;
        DelayI2C();
    }

    SDA_R_OUTPUT();
    SDA_R = 0;
    DelayI2C();
    SCL_R = 1;
    DelayI2C();
    DelayI2C();
    DelayI2C();
    SCL_R = 0;
    DelayI2C();
    SDA_R_INPUT();
    DelayI2C();
    DelayI2C();
    DelayI2C();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        SCL_R = 1;
        DelayI2C();
        temp2 <<= 1;
        if(!SDA_R)
        {
            temp2 |= 1;
        }
        SCL_R = 0;
        DelayI2C();
    }
    return ((uint16_t)temp1 | (temp2 << 8));
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
