/*
 *  Display Library
 *
 *  Created on: Apr 19, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "display.h"

/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
const uint8_t display_coms[]=
{
	dbit(comm_1),
	dbit(comm_2),
	dbit(comm_3),
	dbit(comm_4),
	dbit(comm_5),
	dbit(comm_6)
};
const uint8_t display_characters[]=
{
	(dbit(seg_a)|dbit(seg_b)|dbit(seg_c)|dbit(seg_d)|dbit(seg_e)|dbit(seg_f)),// 0
	(dbit(seg_b)|dbit(seg_c)),// 1
	(dbit(seg_a)|dbit(seg_b)|dbit(seg_d)|dbit(seg_e)|dbit(seg_g)),// 2
	(dbit(seg_a)|dbit(seg_b)|dbit(seg_c)|dbit(seg_d)|dbit(seg_g)),// 3
	(dbit(seg_b)|dbit(seg_c)|dbit(seg_f)|dbit(seg_g)),// 4
	(dbit(seg_a)|dbit(seg_c)|dbit(seg_d)|dbit(seg_f)|dbit(seg_g)),// 5
	(dbit(seg_a)|dbit(seg_c)|dbit(seg_d)|dbit(seg_e)|dbit(seg_f)|dbit(seg_g)),// 6
	(dbit(seg_a)|dbit(seg_b)|dbit(seg_c)|dbit(seg_f)),// 7
	(dbit(seg_a)|dbit(seg_b)|dbit(seg_c)|dbit(seg_d)|dbit(seg_e)|dbit(seg_f)|dbit(seg_g)),// 8
	(dbit(seg_a)|dbit(seg_b)|dbit(seg_c)|dbit(seg_d)|dbit(seg_f)|dbit(seg_g)),// 9
	(dbit(seg_a)|dbit(seg_b)|dbit(seg_c)|dbit(seg_e)|dbit(seg_f)|dbit(seg_g)),// A
	(dbit(seg_c)|dbit(seg_d)|dbit(seg_e)|dbit(seg_f)|dbit(seg_g)),// B
	(dbit(seg_a)|dbit(seg_d)|dbit(seg_e)|dbit(seg_f)),// C
	(dbit(seg_b)|dbit(seg_c)|dbit(seg_d)|dbit(seg_e)|dbit(seg_g)),// D
	(dbit(seg_a)|dbit(seg_d)|dbit(seg_e)|dbit(seg_f)|dbit(seg_g)),// E
	(dbit(seg_a)|dbit(seg_e)|dbit(seg_f)|dbit(seg_g)),// F
	(dbit(seg_g)),// -
	(dbit(seg_d)|dbit(seg_g)),// =
	(dbit(seg_d)|dbit(seg_e)|dbit(seg_f)),// L
	(dbit(seg_c)|dbit(seg_d)|dbit(seg_e)|dbit(seg_g)),// o
	(dbit(seg_a)|dbit(seg_b)|dbit(seg_e)|dbit(seg_f)|dbit(seg_g)),// P
	(dbit(seg_e)|dbit(seg_g)),// R	
	(dbit(seg_b)|dbit(seg_d)|dbit(seg_f)|dbit(seg_g)),// U	
	(dbit(seg_d)),// _	
	(dbit(seg_b)|dbit(seg_c)|dbit(seg_e)|dbit(seg_f)|dbit(seg_g)),// H		
	(dbit(seg_a)|dbit(seg_b)|dbit(seg_c)|dbit(seg_e)|dbit(seg_f)),// Bridge
	0  // ' ' off
};
volatile uint8_t display_buffer[NUMBEROFDISPLAY];
/****************************************************************************/
void HC595SendValue(uint16_t value) 
{
	uint16_t i=0x8000;
	while(i)
	{		
		if(value & i)
		{			
			DS_595_pin_high;
		}
		else
		{
			DS_595_pin_low;
		}				
		SH_CP_595_pin_high;
		i>>=1;		
		SH_CP_595_pin_low;		
	}		
	ST_CP_595_pin_high;
	_nop();	
	ST_CP_595_pin_low;
}
/****************************************************************************/
void Refresh_Display(void)
{
	static uint8_t step=0;	
#ifdef catode_display
	if(display_buffer[step])// Skip display if no segment		
#else
	if(~display_buffer[step])
#endif	
	{				
		HC595SendValue( (uint16_t)((uint16_t)display_buffer[step]<<8) | display_coms[step] ); 																		
	}
	step++;
	step%=NUMBEROFDISPLAY;
}
/****************************************************************************/
void Write_Display(uint8_t index, uint8_t value)
{
#ifdef catode_display
	display_buffer[index]=value;	 
#else
	display_buffer[index]=~value;
#endif
}
/****************************************************************************/
void Display_DotPointWrite(Display_t sel, bool dot_point)
{
	if(dot_point==TRUE)
	{
#ifdef catode_display
		display_buffer[sel]|=dbit(seg_db); 
#else
		display_buffer[sel]&=~(dbit(seg_db));
#endif		
	}
	else
	{
#ifdef catode_display
		display_buffer[sel]&=~(dbit(seg_db));	 
#else
		display_buffer[sel]|=dbit(seg_db);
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
		case  '9':temp=value-'0';break;
		case  'A':
		case  'B':
		case  'C':
		case  'D':
		case  'E':
		case  'F':temp=(value-'A')+10;break;
		case  'S':temp=5;break;			
		case  '-':temp=16;break;
		case  '=':temp=17;break;		
		case  'L':temp=18;break;
		case  'o':temp=19;break;
		case  'P':temp=20;break;
		case  'R':temp=21;break;
		case  'U':temp=22;break;
		case  '_':temp=23;break;			
		case  'H':temp=24;break;	
		case  'n':temp=25;break;
		case  ' ':temp=26;break;
		default: temp=16; break;//'-'
	}	
	Write_Display(sel, display_characters[temp]);
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/