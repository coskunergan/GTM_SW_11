/*
 *  Display Headers
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __DISPLAY_H
#define __DISPLAY_H

#include "USER_PROGRAM.H"

typedef enum 
{
	DISPLAY_1=0,	
	DISPLAY_2,	
	DISPLAY_3,
	DISPLAY_4,
	DISPLAY_5,
	DISPLAY_6,
	NUMBEROFDISPLAY,	
}Display_t;

#define DISPLAY_DB1 DISPLAY_1
#define DISPLAY_DB2 DISPLAY_2
#define DISPLAY_ZONE(x)  (x+2)

#define seg_a	0
#define seg_b	1
#define seg_c	2
#define seg_d	7
#define seg_e	6
#define seg_f	5
#define seg_g	4 
#define seg_db  3
#define dbit(x)  (1<<x)

void Display_Time_Tick(void);
void PowerOn_Display_Full(void);

void Display_CharacterWrite(Display_t sel, char value);
void Display_DotPointWrite(Display_t sel, bool dot_point);

#endif
