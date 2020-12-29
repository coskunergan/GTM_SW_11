
/*
 *  Define Pin Map Headers
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#define SOFTWARE_VERSION  10
#define HARDWARE_VERSION  10

//---------------------------
#define DEFAULT_POWER_LIMIT  7200
//---------------------------

//!!!!!!!!!!!!!!!!!!!!!!!!
//#define TEST_MODE
//!!!!!!!!!!!!!!!!!!!!!!!!

#define CN4_LED_PWM
//#define CN4_INFLOW
#define SLIDER_MODE
//#define FAN_SWAP_ACTIVE // normal ITS slider da bu satir kapali olmali
#define BRIDGE_AB_ACTIVE
#define BRIDGE_CD_ACTIVE
//#define BRIDGE_EF_ACTIVE  // only 6 zone future

#define IRDA_CONTROL_ACTIVE
#define PAN_DEDECT_ACTIVE

//---------------------------
#define NUMBER_OF_BRIDGE 2 // aktif olmasa bile bridge opsiyon degeri girilmeli!
//---------------------------

#define _MSEC(x)  ((uint16_t)x/100)
#define _SEC(x)  ((uint16_t)x*10)
#define _MIN(x)  (_SEC(x)*60)

#define PWM_595_CLK _pa2
#define PWM_595_DTA _pa0

#define INFLOW_PWM  	_pa2
#define INFLOW_ON_OFF 	_pa0

#define IRDA_PIN   _pa1

#define ST_CP_595_pin_low   _pc2=0
#define ST_CP_595_pin_high  _pc2=1
#define SH_CP_595_pin_low  	_pc3=0
#define SH_CP_595_pin_high  _pc3=1
#define DS_595_pin_low   	_pc1=0
#define DS_595_pin_high   	_pc1=1

#define BEEP_ON         _pes06=1;     
#define BEEP_OFF        _pes06=0;_pe3=0;

#define Relay_Pull()    _pa4=1
#define Relay_Zero()    _pa4=0

#ifdef FAN_SWAP_ACTIVE
#define FAN1_PIN      _pd3
#define FAN2_PIN      _pd0
#else
#define FAN1_PIN      _pd0
#define FAN2_PIN      _pd3
#endif

#define FAN1_RUN()    FAN1_PIN=1
#define FAN1_OFF()    FAN1_PIN=0
#define FAN2_RUN()    FAN2_PIN=1
#define FAN2_OFF()    FAN2_PIN=0

#define KEY_BEEP_MS   		200
#define START_BEEP_MS   	500
#define ALARM_BEEP_MS   	500
#define FAIL_BEEP_MS		2000
#define DEFAULT_TIME_VALUE 	10

#define FULL_SEGMENT_TEST_DELAY     _SEC(1)
#define ZONE_STATE_PROCCES_TIMEOUT	_MSEC(100)
#define UART_PROCCES_TIMEOUT		_MSEC(200)
#define FAN_PROCCES_TIMEOUT			_SEC(1)
#define SYSTEM_OFF_TIMEOUT  		_MIN(1)
#define ALARM_BEEP_TIMEOUT 			_SEC(30)
#define BOOST_TIMEOUT   			_MIN(5)
#define MENU_TIMEOUT    			_SEC(5)
#define ZONE_COMMUNICATIN_TIMEOUT 	_SEC(30)
#define PAN_TIMEOUT  				_SEC(5)
#define PAN_EXIT_TIMEOUT  			_SEC(55)
#define DISPLAY_FLIP_TIMEOUT  		_MSEC(500)
#define KEY_LONG_PRESS_TIMEOUT 		_MSEC(1500)
#define KEY_LOCK_DISPLAY_TIMEOUT 	_SEC(1)
#define MULTI_KEY_PRESS_TIMEOUT     _SEC(10)
#define ALARM_TONE_TIMEOUT 			_SEC(1)
#define VERSION_SHOW_TIMEOUT 		_SEC(1)
#define FAST_KEY_TIMEOUT			_MSEC(500)
#define POWER_LIMIT_PROCCES_TIMEOUT _MSEC(500)
#define TIME_DISPLAY_PROCCES_TIMEOUT _MSEC(200)
#define POWER_REDUCTION_TIMEOUT 	_MIN(10)
#define IRDA_PROCCES_TIMEOUT		_SEC(1)
#define SYSTEM_SAFETY_TIMEOUT		_MIN(90)
#define BRIDGE_ACTIVATE_TIMEOUT		_SEC(1)

#define ALARM_REPEAT_VALUE	30

#define KEY_ON_OFF		4
#define KEY_LOCK		8
#define KEY_TIMER		1
#define KEY_BOOST		2
#define KEY_ZONE1		(1<<12)
#define KEY_ZONE2		(2<<12)
#define KEY_ZONE3		(128<<8)
#define KEY_ZONE4		(64<<8)
#define KEY_S1			16
#define KEY_S2			32
#define KEY_S3			(4<<8)
#define KEY_S4			(2<<8)
#define KEY_S5			128
#define KEY_S6			64

#define disableinterrupt() 	_emi=0
#define enableinterrupt() 	_emi=1

#define case_group(x)  \
        case ZONE1_##x:\
        case ZONE2_##x:\
        case ZONE3_##x:\
        case ZONE4_##x

#define timer_group(x)  \
        ZONE1_##x,\
        ZONE2_##x,\
        ZONE3_##x,\
        ZONE4_##x
        