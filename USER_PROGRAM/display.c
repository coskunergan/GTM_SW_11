/*
 *  Display Library
 *
 *  Created on: Apr 19, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "display.h"

#define BIT_DELAY_TIME 20
#define PARITY_BIT_DELAY_OFFSET 3
#define START_BIT_DELAY_OFFSET 2
#define STOP_BIT_DELAY_OFFSET 2

#define CLOCK_DELAY_TIME 38

#define HIGH_CONTRAST_CMD  0xBA
#define LOW_CONTRAST_CMD  0x86

#define SLEEP_DISPLAY_TIMEOUT 900  // 45 sec

uint8_t Temp_videoRamOven[4][6];
uint8_t Temp_Cmd[4][2];
//uint8_t SlideShowCnt = 0;
uint8_t SlideShowMode = 1;
// const uint8_t SlideShow[11][2] =
// {
//     {0x00, 0x00},
//     {0x80, 0x00},
//     {0xC4, 0x00},
//     {0xE4, 0x00},
//     {0xF4, 0x00},
//     {0xFE, 0x00},
//     {0xFE, 0x01},
//     {0xFE, 0x03},
//     {0xFF, 0x07},
//     {0xFF, 0x8F},
//     {0xFF, 0xCF}
// };
/*************************************************************************/
/*************************************************************************/
/*************************************************************************/
void ReLoadShowStart(void)
{
    SlideShowMode = 1;
}
/*************************************************************************/
void LoadShowStart(void)
{
    SlideShowMode = 0;
}
/*************************************************************************/
void Delay_Xus(volatile uint8_t t)
{
    while(t)
    {
        t--;
    }
}
/*************************************************************************/
void DelayMs(volatile uint8_t t)
{
    while(t)
    {
        t--;
        Delay_Xus(250);
        Delay_Xus(250);
        Delay_Xus(250);
        Delay_Xus(150);
    }
}
/*************************************************************************/
void All_Display_SpecVal(void)
{
    uint8_t byte, bits, i = 0, bit_odd_even[4] = {0};

    for(byte = 0; byte < 4; byte++)
    {
        for(bits = 0; bits < 11; bits++)
        {
            switch(bits)
            {
                //----------------------------------------------
                case 0:
                {
                    i = 0x01;
                    bit_odd_even[0] = 0;
                    bit_odd_even[1] = 0;
                    bit_odd_even[2] = 0;
                    bit_odd_even[3] = 0;
                    TM1652_Lup = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    TM1652_Rup = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    TM1652_OvenC = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    TM1652_OvenD = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 8:
                case 7:
                case 6:
                case 5:
                case 4:
                case 3:
                case 2:
                    i = (i << 1);
                case 1:
                {

                    if(Temp_videoRamOven[0][byte]&i)
                    {
                        TM1652_Lup = 1;
                        bit_odd_even[0]++;
                    }
                    else
                    {
                        TM1652_Lup = 0;
                    }
                    if(Temp_videoRamOven[1][byte]&i)
                    {
                        TM1652_Rup = 1;
                        bit_odd_even[1]++;
                    }
                    else
                    {
                        TM1652_Rup = 0;
                    }
                    if(Temp_videoRamOven[2][byte]&i)
                    {
                        TM1652_OvenC = 1;
                        bit_odd_even[2]++;
                    }
                    else
                    {
                        TM1652_OvenC = 0;
                    }
                    if(Temp_videoRamOven[3][byte]&i)
                    {
                        TM1652_OvenD = 1;
                        bit_odd_even[3]++;
                    }
                    else
                    {
                        TM1652_OvenD = 0;
                    }
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 9:
                {
                    if(bit_odd_even[0] % 2)
                    {
                        TM1652_Lup = 0;
                    }
                    else                        //???'1'
                    {
                        TM1652_Lup = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[1] % 2)
                    {
                        TM1652_Rup = 0;
                    }
                    else                        //???'1'
                    {
                        TM1652_Rup = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[2] % 2)
                    {
                        TM1652_OvenC = 0;
                    }
                    else                        //???'1'
                    {
                        TM1652_OvenC = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[3] % 2)
                    {
                        TM1652_OvenD = 0;
                    }
                    else                        //???'1'
                    {
                        TM1652_OvenD = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 10:
                {
                    TM1652_Lup = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    TM1652_Rup = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    TM1652_OvenC = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    TM1652_OvenD = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    //Delay_Xus(BIT_DELAY_TIME);
                }
                break;
            }
        }
    }
}
/*************************************************************************/
void Clock_Display_SpecVal(void)
{
    uint8_t byte, bits, i = 0, bit_odd_even = 0;

    for(byte = 4; byte < 6; byte++)
    {
        for(bits = 0; bits < 11; bits++)
        {
            switch(bits)
            {
                //----------------------------------------------
                case 0:
                {
                    i = 0x01;
                    bit_odd_even = 0;
                    TM1652_Lup = 0;
                    Delay_Xus(CLOCK_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 8:
                case 7:
                case 6:
                case 5:
                case 4:
                case 3:
                case 2:
                    i = (i << 1);
                case 1:
                {
                    if(Temp_videoRamOven[0][byte]&i)
                    {
                        TM1652_Lup = 1;
                        bit_odd_even++;
                    }
                    else
                    {
                        TM1652_Lup = 0;
                    }
                    Delay_Xus(CLOCK_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 9:
                {
                    if(bit_odd_even % 2)
                    {
                        TM1652_Lup = 0;
                    }
                    else                        //???'1'
                    {
                        TM1652_Lup = 1;
                    }
                    Delay_Xus(CLOCK_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 10:
                {
                    TM1652_Lup = 1;
                    Delay_Xus(CLOCK_DELAY_TIME);
                }
                break;
            }
        }
    }
}
/*************************************************************************/
void All_Display_CmdVal(void)
{
    uint8_t byte, bits, i = 0, bit_odd_even[4] = {0};

    for(byte = 0; byte < 2; byte++)
    {
        for(bits = 0; bits < 11; bits++)
        {
            switch(bits)
            {
                //----------------------------------------------
                case 0:
                {
                    i = 0x01;
                    bit_odd_even[0] = 0;
                    bit_odd_even[1] = 0;
                    bit_odd_even[2] = 0;
                    bit_odd_even[3] = 0;
                    TM1652_Lup = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    TM1652_Rup = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    TM1652_OvenC = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    TM1652_OvenD = 0;
                    Delay_Xus(START_BIT_DELAY_OFFSET);
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;

                //----------------------------------------------
                //??????        8?bit(52us),????,LSB
                case 8:
                case 7:
                case 6:
                case 5:
                case 4:
                case 3:
                case 2:
                    i = (i << 1);
                case 1:
                {
                    if(Temp_Cmd[0][byte]&i)
                    {
                        TM1652_Lup = 1;
                        bit_odd_even[0]++;
                    }
                    else
                    {
                        TM1652_Lup = 0;
                    }
                    if(Temp_Cmd[1][byte]&i)
                    {
                        TM1652_Rup = 1;
                        bit_odd_even[1]++;
                    }
                    else
                    {
                        TM1652_Rup = 0;
                    }
                    if(Temp_Cmd[2][byte]&i)
                    {
                        TM1652_OvenC = 1;
                        bit_odd_even[2]++;
                    }
                    else
                    {
                        TM1652_OvenC = 0;
                    }
                    if(Temp_Cmd[3][byte]&i)
                    {
                        TM1652_OvenD = 1;
                        bit_odd_even[3]++;
                    }
                    else
                    {
                        TM1652_OvenD = 0;
                    }
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 9:
                {
                    if(bit_odd_even[0] % 2)
                    {
                        TM1652_Lup = 0;
                    }
                    else                        //???'1'
                    {
                        TM1652_Lup = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[1] % 2)
                    {
                        TM1652_Rup = 0;
                    }
                    else                        //???'1'
                    {
                        TM1652_Rup = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[2] % 2)
                    {
                        TM1652_OvenC = 0;
                    }
                    else                        //???'1'
                    {
                        TM1652_OvenC = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    if(bit_odd_even[3] % 2)
                    {
                        TM1652_OvenD = 0;
                    }
                    else                        //???'1'
                    {
                        TM1652_OvenD = 1;
                    }
                    Delay_Xus(PARITY_BIT_DELAY_OFFSET);
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
                //----------------------------------------------
                case 10:
                {
                    TM1652_Lup = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    TM1652_Rup = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    TM1652_OvenC = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    TM1652_OvenD = 1;
                    Delay_Xus(STOP_BIT_DELAY_OFFSET);
                    Delay_Xus(BIT_DELAY_TIME);
                }
                break;
            }
        }
    }
}
/*************************************************************************/
void Display_Time_Tick(void)
{
    volatile static uint8_t showtime, slideShow_time = 0, cmdtime;
    volatile static uint8_t addto1ms = 0;
    volatile static uint16_t sleep_display_count[4];

    //--------------------------------------
    if((++slideShow_time % 8) == 0)
    {
        slideShow_time = 0;
        // sleep_display_count[0]++;
        // sleep_display_count[1]++;
        // sleep_display_count[2]++;
        // sleep_display_count[3]++;
        // //-------------------------------------
        // Temp_videoRamOven[0][1] = videoRamOvenA[0];
        // Temp_videoRamOven[0][2] = videoRamOvenA[1];
        // Temp_videoRamOven[0][3] = videoRamOvenA[2];
        // Temp_videoRamOven[0][4] = videoRamClock[0];
        // Temp_videoRamOven[0][5] = videoRamClock[1];
        // Temp_videoRamOven[1][1] = videoRamOvenB[0];
        // Temp_videoRamOven[1][2] = videoRamOvenB[1];
        // Temp_videoRamOven[1][3] = videoRamOvenB[2];
        // Temp_videoRamOven[2][1] = videoRamOvenC[0];
        // Temp_videoRamOven[2][2] = videoRamOvenC[1];
        // Temp_videoRamOven[2][3] = videoRamOvenC[2];
        // Temp_videoRamOven[3][1] = videoRamOvenD[0];
        // Temp_videoRamOven[3][2] = videoRamOvenD[1];
        // Temp_videoRamOven[3][3] = videoRamOvenD[2];

        // if((SlideShowCnt == 0) || (SlideShowCnt == 10))
        // {
        //     if(videoRamOvenA[0] == 0x90)// pause
        //     {
        //         sleep_display_count[0] = SLEEP_DISPLAY_TIMEOUT;
        //         sleep_display_count[1] = SLEEP_DISPLAY_TIMEOUT;
        //         sleep_display_count[2] = SLEEP_DISPLAY_TIMEOUT;
        //         sleep_display_count[3] = SLEEP_DISPLAY_TIMEOUT;
        //         Temp_Cmd[0][1] = LOW_CONTRAST_CMD;
        //         Temp_Cmd[1][1] = LOW_CONTRAST_CMD;
        //         Temp_Cmd[2][1] = LOW_CONTRAST_CMD;
        //         Temp_Cmd[3][1] = LOW_CONTRAST_CMD;
        //         Temp_videoRamOven[0][2] = 0x0;
        //         Temp_videoRamOven[0][3] = 0x0;
        //         Temp_videoRamOven[1][2] = 0x0;
        //         Temp_videoRamOven[1][3] = 0x0;
        //         Temp_videoRamOven[2][2] = 0x0;
        //         Temp_videoRamOven[2][3] = 0x0;
        //         Temp_videoRamOven[3][2] = 0x0;
        //         Temp_videoRamOven[3][3] = 0x0;
        //     }
        //     else
        //     {
        //         if(((videoRamOvenA[0] == 0x10 || videoRamOvenA[0] == 0x76) && SlideShowMode == 0) && videoRamClock[0] == 0x10)
        //         {
        //             if(videoRamOvenA[0] != 0x76) // heat "H" char
        //             {
        //                 Temp_videoRamOven[0][1] = 0;
        //             }
        //             Temp_videoRamOven[0][4] = 0x0;
        //             Temp_videoRamOven[0][5] = 0x0;
        //             Temp_Cmd[0][1] = LOW_CONTRAST_CMD;
        //             if(sleep_display_count[0] > SLEEP_DISPLAY_TIMEOUT)
        //             {
        //                 sleep_display_count[0] = SLEEP_DISPLAY_TIMEOUT;
        //                 Temp_videoRamOven[0][2] = 0x87;
        //                 Temp_videoRamOven[0][3] = 0x00;
        //             }
        //             else
        //             {
        //                 Temp_videoRamOven[0][2] = 0xFF;
        //                 Temp_videoRamOven[0][3] = 0xCF;
        //             }
        //         }
        //         else
        //         {
        //             if((videoRamOvenA[0] == 0x10 || videoRamOvenA[0] == 0x76) && SlideShowMode == 0)
        //             {
        //                 if(videoRamOvenA[0] != 0x76) // heat "H" char
        //                 {
        //                     Temp_videoRamOven[0][1] = 0;
        //                 }
        //                 if(sleep_display_count[0] > SLEEP_DISPLAY_TIMEOUT)
        //                 {
        //                     sleep_display_count[0] = SLEEP_DISPLAY_TIMEOUT;
        //                     Temp_videoRamOven[0][2] = 0x87;
        //                     Temp_videoRamOven[0][3] = 0x00;
        //                 }
        //                 else
        //                 {
        //                     Temp_videoRamOven[0][2] = 0xFF;
        //                     Temp_videoRamOven[0][3] = 0xCF;
        //                 }
        //             }
        //             if(videoRamClock[0] == 0x10)
        //             {
        //                 Temp_videoRamOven[0][4] = 0x0;
        //                 Temp_videoRamOven[0][5] = 0x0;
        //             }
        //             else
        //             {
        //                 sleep_display_count[0] = SLEEP_DISPLAY_TIMEOUT;
        //                 sleep_display_count[1] = SLEEP_DISPLAY_TIMEOUT;
        //                 sleep_display_count[2] = SLEEP_DISPLAY_TIMEOUT;
        //                 sleep_display_count[3] = SLEEP_DISPLAY_TIMEOUT;
        //             }

        //             if(videoRamOvenA[0] != 0x76) // heat "H" char
        //             {
        //                 Temp_Cmd[0][1] = HIGH_CONTRAST_CMD;
        //             }
        //             if((Temp_videoRamOven[0][2] & 0xF8) > 0)
        //             {
        //                 Temp_videoRamOven[0][2] |= 0x7;
        //             }
        //         }
        //         if((videoRamOvenB[0] == 0x10 || videoRamOvenB[0] == 0x76)  && SlideShowMode == 0)
        //         {
        //             if(videoRamOvenB[0] != 0x76) // heat "H" char
        //             {
        //                 Temp_videoRamOven[1][1] = 0;
        //             }

        //             Temp_Cmd[1][1] = LOW_CONTRAST_CMD;
        //             if(sleep_display_count[1] > SLEEP_DISPLAY_TIMEOUT)
        //             {
        //                 sleep_display_count[1] = SLEEP_DISPLAY_TIMEOUT;
        //                 Temp_videoRamOven[1][2] = 0x87;
        //                 Temp_videoRamOven[1][3] = 0x00;
        //             }
        //             else
        //             {
        //                 Temp_videoRamOven[1][2] = 0xFF;
        //                 Temp_videoRamOven[1][3] = 0xCF;
        //             }
        //         }
        //         else
        //         {
        //             if(videoRamOvenB[0] != 0x76) // heat "H" char
        //             {
        //                 Temp_Cmd[1][1] = HIGH_CONTRAST_CMD;
        //             }
        //             if((Temp_videoRamOven[1][2] & 0xF8) > 0)
        //             {
        //                 Temp_videoRamOven[1][2] |= 0x7;
        //             }
        //         }
        //         if((videoRamOvenC[0] == 0x10 || videoRamOvenC[0] == 0x76)  && SlideShowMode == 0)
        //         {
        //             if(videoRamOvenC[0] != 0x76) // heat "H" char
        //             {
        //                 Temp_videoRamOven[2][1] = 0;
        //             }
        //             Temp_Cmd[2][1] = LOW_CONTRAST_CMD;
        //             if(sleep_display_count[2] > SLEEP_DISPLAY_TIMEOUT)
        //             {
        //                 sleep_display_count[2] = SLEEP_DISPLAY_TIMEOUT;
        //                 Temp_videoRamOven[2][2] = 0x87;
        //                 Temp_videoRamOven[2][3] = 0x00;
        //             }
        //             else
        //             {
        //                 Temp_videoRamOven[2][2] = 0xFF;
        //                 Temp_videoRamOven[2][3] = 0xCF;
        //             }
        //         }
        //         else
        //         {
        //             if(videoRamOvenC[0] != 0x76) // heat "H" char
        //             {
        //                 Temp_Cmd[2][1] = HIGH_CONTRAST_CMD;
        //             }
        //             if((Temp_videoRamOven[2][2] & 0xF8) > 0)
        //             {
        //                 Temp_videoRamOven[2][2] |= 0x7;
        //             }
        //         }
        //         if((videoRamOvenD[0] == 0x10 || videoRamOvenD[0] == 0x76) && SlideShowMode == 0)
        //         {
        //             if(videoRamOvenD[0] != 0x76) // heat "H" char
        //             {
        //                 Temp_videoRamOven[3][1] = 0;
        //             }
        //             Temp_Cmd[3][1] = LOW_CONTRAST_CMD;
        //             if(sleep_display_count[3] > SLEEP_DISPLAY_TIMEOUT)
        //             {
        //                 sleep_display_count[3] = SLEEP_DISPLAY_TIMEOUT;
        //                 Temp_videoRamOven[3][2] = 0x87;
        //                 Temp_videoRamOven[3][3] = 0x00;
        //             }
        //             else
        //             {
        //                 Temp_videoRamOven[3][2] = 0xFF;
        //                 Temp_videoRamOven[3][3] = 0xCF;
        //             }
        //         }
        //         else
        //         {
        //             if(videoRamOvenD[0] != 0x76) // heat "H" char
        //             {
        //                 Temp_Cmd[3][1] = HIGH_CONTRAST_CMD;
        //             }
        //             if((Temp_videoRamOven[3][2] & 0xF8) > 0)
        //             {
        //                 Temp_videoRamOven[3][2] |= 0x7;
        //             }
        //         }
        //     }
        // }
        // else
        // {
        //     sleep_display_count[0] = 0;
        //     sleep_display_count[1] = 0;
        //     sleep_display_count[2] = 0;
        //     sleep_display_count[3] = 0;
        //     Temp_Cmd[0][1] = LOW_CONTRAST_CMD;
        //     Temp_Cmd[1][1] = LOW_CONTRAST_CMD;
        //     Temp_Cmd[2][1] = LOW_CONTRAST_CMD;
        //     Temp_Cmd[3][1] = LOW_CONTRAST_CMD;
        //     Temp_videoRamOven[0][1] = SlideShow[SlideShowCnt][0];
        //     Temp_videoRamOven[0][2] = SlideShow[SlideShowCnt][0];
        //     Temp_videoRamOven[0][3] = SlideShow[SlideShowCnt][1];
        //     Temp_videoRamOven[1][1] = SlideShow[SlideShowCnt][0];
        //     Temp_videoRamOven[1][2] = SlideShow[SlideShowCnt][0];
        //     Temp_videoRamOven[1][3] = SlideShow[SlideShowCnt][1];
        //     Temp_videoRamOven[2][1] = SlideShow[SlideShowCnt][0];
        //     Temp_videoRamOven[2][2] = SlideShow[SlideShowCnt][0];
        //     Temp_videoRamOven[2][3] = SlideShow[SlideShowCnt][1];
        //     Temp_videoRamOven[3][1] = SlideShow[SlideShowCnt][0];
        //     Temp_videoRamOven[3][2] = SlideShow[SlideShowCnt][0];
        //     Temp_videoRamOven[3][3] = SlideShow[SlideShowCnt][1];
        // }
        // if(SlideShowMode == 0)
        // {
        //     if(SlideShowCnt < 10)
        //     {
        //         SlideShowCnt++;
        //     }
        // }
        // else
        // {
        //     if(SlideShowCnt > 0)
        //     {
        //         SlideShowCnt--;
        //     }
        // }
    }
    //--------------------------------------
    if(showtime == addto1ms)
    {
        All_Display_SpecVal();
        Clock_Display_SpecVal();
        showtime = addto1ms + 100;
        cmdtime = addto1ms + 50;
    }
    if(cmdtime == addto1ms)
    {
        All_Display_CmdVal();
    }
    //--------------------------------------
    addto1ms++;
}
/*************************************************************************/
void PowerOn_Display_Full(void)
{
    TM1652_Lup = 1;
    TM1652_Rup = 1;
    TM1652_OvenC = 1;
    TM1652_OvenD = 1;

    Temp_videoRamOven[0][0] = 0x08;
    Temp_videoRamOven[1][0] = 0x08;
    Temp_videoRamOven[2][0] = 0x08;
    Temp_videoRamOven[3][0] = 0x08;

    Temp_Cmd[0][0] = 0x18;
    Temp_Cmd[0][1] = HIGH_CONTRAST_CMD;
    Temp_Cmd[1][0] = 0x18;
    Temp_Cmd[1][1] = HIGH_CONTRAST_CMD;
    Temp_Cmd[2][0] = 0x18;
    Temp_Cmd[2][1] = HIGH_CONTRAST_CMD;
    Temp_Cmd[3][0] = 0x18;
    Temp_Cmd[3][1] = HIGH_CONTRAST_CMD;

    Temp_videoRamOven[0][1] = 0xFF;
    Temp_videoRamOven[0][2] = 0xFF;
    Temp_videoRamOven[0][3] = 0xFF;
    Temp_videoRamOven[0][4] = 0xFF;
    Temp_videoRamOven[0][5] = 0xFF;

    Temp_videoRamOven[1][1] = 0xFF;
    Temp_videoRamOven[1][2] = 0xFF;
    Temp_videoRamOven[1][3] = 0xFF;

    Temp_videoRamOven[2][1] = 0xFF;
    Temp_videoRamOven[2][2] = 0xFF;
    Temp_videoRamOven[2][3] = 0xFF;

    Temp_videoRamOven[3][1] = 0xFF;
    Temp_videoRamOven[3][2] = 0xFF;
    Temp_videoRamOven[3][3] = 0xFF;

    DelayMs(50);
    All_Display_SpecVal();
    Clock_Display_SpecVal();
    DelayMs(30);
    All_Display_CmdVal();
}
/*************************************************************************/
/*************************************************************************/
/*************************************************************************/





const uint8_t display_characters[] =
{
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f)), // 0
    (dbit(seg_b) | dbit(seg_c)), // 1
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_d) | dbit(seg_e) | dbit(seg_g)), // 2
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_d) | dbit(seg_g)), // 3
    (dbit(seg_b) | dbit(seg_c) | dbit(seg_f) | dbit(seg_g)), // 4
    (dbit(seg_a) | dbit(seg_c) | dbit(seg_d) | dbit(seg_f) | dbit(seg_g)), // 5
    (dbit(seg_a) | dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // 6
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_f)), // 7
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // 8
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_d) | dbit(seg_f) | dbit(seg_g)), // 9
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // A
    (dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // B
    (dbit(seg_a) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f)), // C
    (dbit(seg_b) | dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_g)), // D
    (dbit(seg_a) | dbit(seg_d) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // E
    (dbit(seg_a) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // F
    (dbit(seg_g)),// -
    (dbit(seg_d) | dbit(seg_g)), // =
    (dbit(seg_d) | dbit(seg_e) | dbit(seg_f)), // L
    (dbit(seg_c) | dbit(seg_d) | dbit(seg_e) | dbit(seg_g)), // o
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // P
    (dbit(seg_e) | dbit(seg_g)), // R
    (dbit(seg_b) | dbit(seg_d) | dbit(seg_f) | dbit(seg_g)), // U
    (dbit(seg_d)),// _
    (dbit(seg_b) | dbit(seg_c) | dbit(seg_e) | dbit(seg_f) | dbit(seg_g)), // H
    (dbit(seg_a) | dbit(seg_b) | dbit(seg_c) | dbit(seg_e) | dbit(seg_f)), // Bridge
    0  // ' ' off
};
volatile uint8_t display_buffer[NUMBEROFDISPLAY];
/****************************************************************************/
void Display_DotPointWrite(Display_t sel, bool dot_point)
{
    if(dot_point == TRUE)
    {
#ifdef catode_display
        display_buffer[sel] |= dbit(seg_db);
#else
        display_buffer[sel] &= ~(dbit(seg_db));
#endif
    }
    else
    {
#ifdef catode_display
        display_buffer[sel] &= ~(dbit(seg_db));
#else
        display_buffer[sel] |= dbit(seg_db);
#endif
    }
}
/****************************************************************************/
void Display_CharacterWrite(Display_t sel, char value)
{
    uint8_t temp;

    switch(value)
    {
        case  '0':
        case  '1':
        case  '2':
        case  '3':
        case  '4':
        case  '5':
        case  '6':
        case  '7':
        case  '8':
        case  '9':
            temp = value - '0';
            break;
        case  'A':
        case  'B':
        case  'C':
        case  'D':
        case  'E':
        case  'F':
            temp = (value - 'A') + 10;
            break;
        case  'S':
            temp = 5;
            break;
        case  '-':
            temp = 16;
            break;
        case  '=':
            temp = 17;
            break;
        case  'L':
            temp = 18;
            break;
        case  'o':
            temp = 19;
            break;
        case  'P':
            temp = 20;
            break;
        case  'R':
            temp = 21;
            break;
        case  'U':
            temp = 22;
            break;
        case  '_':
            temp = 23;
            break;
        case  'H':
            temp = 24;
            break;
        case  'n':
            temp = 25;
            break;
        case  ' ':
            temp = 26;
            break;
        default:
            temp = 16;
            break;//'-'
    }
    switch(sel)
    {
        case DISPLAY_1:
            Temp_videoRamOven[0][4] = display_characters[temp];
            break;
        case DISPLAY_2:
            Temp_videoRamOven[0][5] = display_characters[temp];
            break;
        case DISPLAY_3:
            Temp_videoRamOven[2][1] = display_characters[temp];
            break;
        case DISPLAY_4:
            Temp_videoRamOven[3][1] = display_characters[temp];
            break;
        case DISPLAY_5:
            Temp_videoRamOven[0][1] = display_characters[temp];
            break;
        case DISPLAY_6:
            Temp_videoRamOven[1][1] = display_characters[temp];
            break;
        default:
            break;
    }
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/