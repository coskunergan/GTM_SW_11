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

#define     _nop0()     {_nop();_nop();_nop();_nop();_nop();_nop();_nop(); }

#define     ClearWDT()  { _clrwdt(); _clrwdt1(); _clrwdt2(); }

#define _nop5   _nop6

/****************************************************************************/
void _nop6(void)
{
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
}
/****************************************************************************/
void _nop9(void)
{
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
}
/****************************************************************************/
void Delay11us(void)
{
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
    _nop();
}
/****************************************************************************/
void i2cTouchKey_Write(unsigned char write_byte)
{
    volatile uint8_t    addr;
    volatile uint8_t    bitnum;

    addr = CON_ADDR & 0xFE;

    COMMON_SDA_OUTPUT();
    COMMON_SCL = 0;
    COMMON_SDA = 1;
    Delay11us();
    COMMON_SCL = 1;
    Delay11us();
    COMMON_SDA = 0;
    Delay11us();
    COMMON_SCL = 0;
    Delay11us();
    ClearWDT();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        COMMON_SCL = 0;
        if(addr & 0x80)
        {
            COMMON_SDA = 1;
        }
        else
        {
            COMMON_SDA = 0;
        }
        addr = addr << 1;
        Delay11us();
        COMMON_SCL = 1;
        Delay11us();
        COMMON_SCL = 0;
        ClearWDT();
    }

    COMMON_SDA = 0;
    Delay11us();
    COMMON_SCL = 1;
    Delay11us();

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
        Delay11us();
        COMMON_SCL = 1;
        Delay11us();
        write_byte = write_byte << 1;
        COMMON_SCL = 0;
    }

    COMMON_SCL = 0;
    Delay11us();
    COMMON_SDA = 0;
    Delay11us();
    COMMON_SCL = 1;
    Delay11us();

    COMMON_SCL = 0;
    Delay11us();
    COMMON_SDA = 1;
    COMMON_SDA_INPUT();
}
/****************************************************************************/
unsigned int i2cTouchKey_GetLeft(void)
{
    volatile uint8_t    addr;
    volatile uint8_t    bitnum;

    volatile uint16_t        u16key2byte;

    volatile uint8_t    u8KeyByte1;
    volatile uint8_t    u8KeyByte2;

    addr = CON_ADDR;

    u16key2byte = u8KeyByte1 = u8KeyByte2 = 0;

    SDA_L_OUTPUT();
    SCL_L = 0;
    Delay11us();
    SDA_L = 1;
    Delay11us();
    SCL_L = 1;
    Delay11us();
    SDA_L = 0;
    Delay11us();
    _nop9();
    SCL_L = 0;
    _nop9();
    Delay11us();
    Delay11us();
    _nop9();

    ClearWDT();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        SCL_L = 0;
        _nop9();

        if(addr & 0x80)
        {
            SDA_L = 1;
        }
        else
        {
            SDA_L = 0;
        }
        addr = addr << 1;
        Delay11us();
        SCL_L = 1;
        Delay11us();
        SCL_L = 0;

        ClearWDT();
    }

    SCL_L = 0;
    _nop();
    _nop9();
    _nop();
    SDA_L = 1;
    _nop();
    _nop9();
    _nop();

    SDA_L_INPUT();

    _nop();
    Delay11us();
    _nop();
    SCL_L = 1;
    _nop();
    Delay11us();
    _nop();

    ClearWDT();

    if(SDA_L)
    {
        SCL_L = 0;
        _nop();
        _nop9();
        _nop();
        SDA_L_OUTPUT();
        _nop();
        _nop();
        SDA_L = 1;
        _nop();
        _nop9();
        _nop();
        SCL_L = 1;
        _nop();
        Delay11us();
        Delay11us();
        _nop();

        SCL_L = 0;
        _nop();
        _nop();
        Delay11us();
        _nop();
        SDA_L = 0;
        Delay11us();
        SCL_L = 1;
        _nop9();
        _nop9();
        _nop9();
        SDA_L = 1;
        _nop9();
        _nop();
        return(0);
    }

    ClearWDT();

    _nop();
    SCL_L = 0;
    _nop();
    Delay11us();
    _nop();
    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        SCL_L = 1;
        _nop();
        Delay11us();
        _nop();

        if(SDA_L)
        {
            u8KeyByte1 = u8KeyByte1 << 1;
            u8KeyByte1 = u8KeyByte1 | 0x01;
        }
        else
        {
            u8KeyByte1 = u8KeyByte1 << 1;
        }
        _nop();
        SCL_L = 0;
        _nop();
        Delay11us();
        _nop();

        ClearWDT();
    }

    SCL_L = 0;
    _nop();
    Delay11us();
    _nop();

    SDA_L_OUTPUT();

    _nop();
    SDA_L = 0;
    _nop();
    SCL_L = 1;
    _nop();
    _nop9();
    _nop();


    SCL_L = 0;
    _nop();
    _nop6();
    SDA_L = 1;
    _nop();

    SDA_L_INPUT();

    _nop();
    _nop9();
    _nop();

    ClearWDT();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        SCL_L = 1;
        _nop();
        _nop6();
        _nop();

        if(SDA_L)
        {
            u8KeyByte2 = u8KeyByte2 << 1;
            u8KeyByte2 = u8KeyByte2 | 0x01;
        }
        else
        {
            u8KeyByte2 = u8KeyByte2 << 1;
        }

        SCL_L = 0;
        _nop();
        Delay11us();
        _nop();
        ClearWDT();
    }

    SCL_L = 0;
    _nop();
    _nop9();
    _nop();

    SDA_L_OUTPUT();

    _nop();
    _nop();
    SDA_L = 1;
    _nop();
    _nop9();
    _nop();
    SCL_L = 1;
    _nop();
    Delay11us();
    Delay11us();
    _nop();

    SCL_L = 0;
    _nop();
    Delay11us();
    _nop();
    SDA_L = 0;
    Delay11us();
    SCL_L = 1;
    _nop9();
    _nop9();
    _nop9();
    SDA_L = 1;
    _nop9();
    _nop();

    ClearWDT();

    u16key2byte |= u8KeyByte2 << 8;
    u16key2byte |= u8KeyByte1 << 0;

    u16key2byte ^= 0xFFFF;

    _emi = 1;

    return(u16key2byte);

}
/****************************************************************************/
unsigned int i2cTouchKey_GetRight(void)
{
    volatile uint8_t    addr;
    volatile uint8_t    bitnum;
    volatile uint16_t  u16key2byte;
    volatile uint8_t    u8KeyByte1;
    volatile uint8_t    u8KeyByte2;

    addr = CON_ADDR;

    u16key2byte = u8KeyByte1 = u8KeyByte2 = 0;

    SDA_R_OUTPUT();
    SCL_R = 0;
    Delay11us();
    SDA_R = 1;
    Delay11us();
    SCL_R = 1;
    Delay11us();
    SDA_R = 0;
    Delay11us();
    _nop9();
    SCL_R = 0;
    _nop9();
    Delay11us();
    Delay11us();
    _nop9();

    ClearWDT();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        SCL_R = 0;
        _nop9();
        if(addr & 0x80)
        {
            SDA_R = 1;
        }
        else
        {
            SDA_R = 0;
        }
        addr = addr << 1;
        _nop();
        _nop6();
        SCL_R = 1;
        Delay11us();
        SCL_R = 0;

        ClearWDT();
    }

    SCL_R = 0;
    _nop();
    _nop9();
    _nop();
    SDA_R = 1;
    _nop();
    _nop9();
    _nop();
    SDA_R_INPUT();
    _nop();
    Delay11us();
    _nop();
    SCL_R = 1;
    _nop();
    Delay11us();
    _nop();

    ClearWDT();

    if(SDA_R)
    {

        SCL_R = 0;
        _nop();
        _nop9();
        _nop();
        SDA_R_OUTPUT();
        _nop();
        _nop();
        SDA_R = 1;
        _nop();
        _nop9();
        _nop();
        SCL_R = 1;
        _nop();
        Delay11us();
        Delay11us();
        _nop();

        SCL_R = 0;
        _nop();
        Delay11us();
        _nop();
        SDA_R = 0;
        Delay11us();
        SCL_R = 1;
        _nop9();
        _nop9();
        _nop9();
        SDA_R = 1;
        _nop9();
        _nop();
        return(0);
    }

    ClearWDT();
    SCL_R = 0;
    Delay11us();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        SCL_R = 1;
        _nop6();

        if(SDA_R)
        {
            u8KeyByte1 = u8KeyByte1 << 1;
            u8KeyByte1 = u8KeyByte1 | 0x01;
        }
        else
        {
            u8KeyByte1 = u8KeyByte1 << 1;
        }
        SCL_R = 0;
        Delay11us();

        ClearWDT();
    }

    SCL_R = 0;
    _nop();
    _nop6();
    SDA_R_OUTPUT();
    _nop();
    SDA_R = 0;
    _nop();
    SCL_R = 1;
    _nop();
    _nop9();

    SCL_R = 0;
    _nop();
    _nop6();
    SDA_R = 1;
    _nop();
    SDA_R_INPUT();
    _nop();
    _nop9();

    ClearWDT();

    for(bitnum = 0; bitnum < 8; bitnum++)
    {
        SCL_R = 1;
        _nop5();

        if(SDA_R)
        {
            u8KeyByte2 = u8KeyByte2 << 1;
            u8KeyByte2 = u8KeyByte2 | 0x01;
        }
        else
        {
            u8KeyByte2 = u8KeyByte2 << 1;
        }

        SCL_R = 0;
        Delay11us();

        ClearWDT();
    }

    SCL_R = 0;
    _nop();
    _nop9();
    _nop();
    SDA_R_OUTPUT();
    _nop();
    _nop();
    SDA_R = 1;
    _nop();
    _nop9();
    _nop();
    SCL_R = 1;
    _nop();
    Delay11us();
    Delay11us();
    _nop();

    SCL_R = 0;
    _nop();
    Delay11us();
    _nop();
    SDA_R = 0;
    Delay11us();
    SCL_R = 1;
    _nop9();
    _nop9();
    _nop9();
    SDA_R = 1;
    _nop9();
    _nop();

    ClearWDT();

    u16key2byte |= u8KeyByte2 << 8;
    u16key2byte |= u8KeyByte1 << 0;

    u16key2byte ^= 0xFFFF;

    _emi = 1;

    return(u16key2byte);
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
