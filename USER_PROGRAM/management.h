/*
 *  Oven/Zone Management Control Library
 *
 *  Created on: Dec 6, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __MANAGEMENT_H
#define __MANAGEMENT_H

#include "USER_PROGRAM.H"

#define System_Procces() \
    Procces_Uart();\
    Procces_Scheduled_Timer();\
    Key_Procces();\

void System_TickMs(void);
void System_Initalize(void);
void System_Shutdown(void);
void Key_Procces(void);

#endif 