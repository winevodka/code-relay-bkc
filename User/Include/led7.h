/*****************************************************************************
  *Ten Tep          :     led7.h
  *Ngay             :     28/09/2015
  *Tac Gia          :     MinhHa R&D Team
  *Cong Ty          :     MinhHaGroup
  *Webside          :     mcu.banlinhkien.vn
  *Phien Ban        :     V1.0
  *Tom Tat          :     Khai bao cac ham thuc hien quet LED7
  ******************************************************************************/

#ifndef __LED7_H
#define __LED7_H    28092015

#include "main.h"

#ifndef LED7_DISPLAY_ZERO
    #define LED7_DISPLAY_ZERO   1   // Hien thi so 0: 1 -> hien thi; 0 -> khong hien thi 
#endif 
#define LED7_OFF    1
#define LED7_ON     0

void LED7_DataOut(uint8_t Data);
  
void LED7_Display_1(uint8_t value);
//void LED7_Display_1_Dot2(uint16_t value);

void LED7_Display_2_Dot1(uint32_t value);
void LED7_Display_2_Dot2(uint32_t value);

//void LED7_Display_Digit1(uint16_t digit);
void LED7_Display_Digit2(uint32_t digit);

void LED7_Display_Er(int8_t val);


#endif
/*------------------------------KET THUC FILE-------------------------------
 ______________________________MinhHa R&D Temp______________________________*/