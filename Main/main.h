/*****************************************************************************
  *Ten Tep          :     main.h
  *Ngay             :     24/12/2016
  *Tac Gia          :     MCA team
  *Cong Ty          :     MCA
  *Webside          :     mca.vn
  *Phien Ban        :     V1.0
  *Tom Tat          :     Khai bao cac thu vien.
  *                      Cau hinh mot so chuc nang cho trinh bien dich.
  *                      Cau hinh mot so chuc nang cho CHIP.
  *                      Dinh nghia I/O.
  *
  *
  *****************************************************************************/

#ifndef __MAIN_H
#define __MAIN_H    24122016    

#define FLASH_ADDR _Pragma("location=\"FLASH\"")
/*    Kieu So Nguyen Co Dau    */
typedef  long  int    int32_t;
typedef  int          int16_t;
typedef  char         int8_t;

/*	Kieu So Nguyen Khong Dau */
typedef unsigned long  uint32_t;
typedef unsigned int   uint16_t;
typedef unsigned char  uint8_t;
/*	Kieu So Thuc */
typedef   float            float32_t;

/******************************************************************************
  COMPILER LIB - COMPILER LIB - COMPILER LIB - COMPILER LIB - COMPILER LIB
******************************************************************************/
#include "stdio.h"
#include "string.h"
#include "math.h"
/******************************************************************************
  FW LIB - FW LIB - FW LIB - FW LIB - FW LIB - FW LIB - FW LIB - FW LIB - FW LIB 
******************************************************************************/
#include "defstm8s.h"
#include "stm8s_clk.h"
#include "stm8s_uart2.h"
#include "stm8s_tim2.h"
#include "stm8s_tim3.h"
#include "stm8s_exti.h"
#include "stm8s_flash.h"
#include "stm8s_tim1.h"
/******************************************************************************
  USERSTM8 LIB - USERSTM8 LIB - USERSTM8 LIB - USERSTM8 LIB - USERSTM8 LIB 
******************************************************************************/
#include "user_delay.h"
#include "user_gpio.h"
#include "user_uart2.h"
#include "user_timer.h"
#include "user_eeprom.h"
/******************************************************************************
  USER LIB - USER LIB - USER LIB - USER LIB - USER LIB - USER LIB - USER LIB
******************************************************************************/
#include "led7.h"
#include "set_funtion.h"
/******************************************************************************
DEFINE GPIO - DEFINE GPIO - DEFINE GPIO - DEFINE GPIO - DEFINE GPIO - DEFINE GPIO
******************************************************************************/
//______________________I/O A ____________________________
//______________________I/O B ____________________________
//______________________I/O C ____________________________
//______________________I/O D ____________________________
//______________________I/O E ____________________________
//______________________I/O F ____________________________
//______________________I/O G ____________________________
//______________________I/O H ____________________________
//______________________I/O I ____________________________
/******************************************************************************
USER DEFINE - USER DEFINE - USER DEFINE - USER DEFINE - USER DEFINE - USER DEFI 
******************************************************************************/
#define LED7_DATA_A      PORTC_3
#define LED7_DATA_B      PORTC_5
#define LED7_DATA_C      PORTG_1
#define LED7_DATA_D      PORTC_7
#define LED7_DATA_E      PORTC_6
#define LED7_DATA_F      PORTC_4
#define LED7_DATA_G      PORTC_2
#define LED7_DATA_DP     PORTG_0

#define POWER_LED1        PORTE_7
#define POWER_LED2        PORTE_6
#define POWER_LED3        PORTE_0
#define POWER_LED4        PORTE_1
#define POWER_LED5        PORTE_2
#define POWER_LED6        PORTE_3

#define STT               PORTB_6
#define CK1               PORTB_5
#define CK10              PORTB_4
#define CK50              PORTB_3      

#define SET	          PIND_4
#define UP		  PIND_3
#define DOWN	          PIND_2


#define MODE              PIND_7
#define INPUT2            PINA_5
#define INPUT1            PINA_6

#define RELAY	          PORTD_0

#define PRESS             0
#define NOT_PRESS         1
#define ON              0  
#define OFF             1

#define	PRESS			0
#define NOT_PRESS		1

#endif

/*------------------------------KET THUC FILE-------------------------------
 _________________________________MCA Team__________________________________*/  