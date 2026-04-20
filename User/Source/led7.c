/*****************************************************************************
  *Ten Tep          :     led7.h
  *Ngay             :     28/09/2015
  *Tac Gia          :     MinhHa R&D Team
  *Cong Ty          :     MinhHaGroup
  *Webside          :     mcu.banlinhkien.vn
  *Phien Ban        :     V1.0
  *Tom Tat          :     Khai bao cac ham thuc hien quet LED7

    #define LED7_DATA_A      PORTC_7
    #define LED7_DATA_B      PORTD_3
    #define LED7_DATA_C      PORTC_5
    #define LED7_DATA_D      PORTC_3
    #define LED7_DATA_E      PORTB_4
    #define LED7_DATA_F      PORTD_2
    #define LED7_DATA_G      PORTC_6
    #define LED7_DATA_DP     PORTC_4

    #define POWER_LED4        PORTB_5
    #define POWER_LED1        PORTD_4
    #define POWER_LED2        PORTD_5
    #define POWER_LED3        PORTD_6
  ******************************************************************************/

#include "led7.h"

#if (__LED7_H!=28092015)
    #error "Includes Sai File led7.h"
#endif

static uint8_t Led7_Font[10]= {0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90};
static uint8_t Led7_Font_Dot[10] = {0x40, 0x79, 0x24, 0x30, 0x19, 0x12, 0x02, 0x78, 0x00, 0x10};


void LED7_DataOut(uint8_t Data)
{
    LED7_DATA_A=(Data&0x01)?1:0;
    LED7_DATA_B=(Data&0x02)?1:0;
    LED7_DATA_C=(Data&0x04)?1:0;
    LED7_DATA_D=(Data&0x08)?1:0;
    LED7_DATA_E=(Data&0x10)?1:0;
    LED7_DATA_F=(Data&0x20)?1:0;
    LED7_DATA_G=(Data&0x40)?1:0;
    LED7_DATA_DP=(Data&0x80)?1:0;           
}


void LED7_Display_1(uint8_t value)
{
    uint8_t chuc, dv;
    
    chuc = value/10;
    dv = value%10;
    
    LED7_DataOut(Led7_Font[chuc]);
    POWER_LED1 = LED7_ON;
    delay_ms(1);
    POWER_LED1 = LED7_OFF;
    
    LED7_DataOut(Led7_Font[dv]);
    POWER_LED2 = LED7_ON;
    delay_ms(1);
    POWER_LED2 = LED7_OFF;
    
} 

void LED7_Display_2_Dot1(uint32_t value)
{
    uint32_t nghin, tram, chuc, dv, n;
    
    nghin = value /1000;
    n = value %1000;
    tram = n/100;
    n = n%100;
    chuc = n/10;
    dv = n%10;
    
    LED7_DataOut(Led7_Font_Dot[nghin]);
    POWER_LED3 = LED7_ON;
    delay_ms(1);
    POWER_LED3 = LED7_OFF;
    
    LED7_DataOut(Led7_Font[tram]);
    POWER_LED4 = LED7_ON;
    delay_ms(1);
    POWER_LED4 = LED7_OFF;
    
    LED7_DataOut(Led7_Font[chuc]);
    POWER_LED5 = LED7_ON;
    delay_ms(1);
    POWER_LED5 = LED7_OFF;
    
    LED7_DataOut(Led7_Font[dv]);
    POWER_LED6 = LED7_ON;
    delay_ms(1);
    POWER_LED6 = LED7_OFF;
} 

/*void LED7_Display_1_Dot2(uint16_t value)
{
    uint16_t nghin, tram, chuc, dv, n;
    
    nghin = value /1000;
    n = value %1000;
    tram = n/100;
    n = n%100;
    chuc = n/10;
    dv = n%10;
    
    LED7_DataOut(Led7_Font[nghin]);
    POWER_LED1 = LED7_ON;
    delay_ms(1);
    POWER_LED1 = LED7_OFF;
    
    LED7_DataOut(Led7_Font_Dot[tram]);
    POWER_LED2 = LED7_ON;
    delay_ms(1);
    POWER_LED2 = LED7_OFF;
    
    LED7_DataOut(Led7_Font[chuc]);
    POWER_LED3 = LED7_ON;
    delay_ms(1);
    POWER_LED3 = LED7_OFF;
    
    LED7_DataOut(Led7_Font[dv]);
    POWER_LED4 = LED7_ON;
    delay_ms(1);
    POWER_LED4 = LED7_OFF;
} */

void LED7_Display_2_Dot2(uint32_t value)
{
    uint32_t nghin, tram, chuc, dv, n;
    
    nghin = value /1000;
    n = value %1000;
    tram = n/100;
    n = n%100;
    chuc = n/10;
    dv = n%10;
    
    LED7_DataOut(Led7_Font[nghin]);
    POWER_LED3 = LED7_ON;
    delay_ms(1);
    POWER_LED3 = LED7_OFF;
    
    LED7_DataOut(Led7_Font_Dot[tram]);
    POWER_LED4 = LED7_ON;
    delay_ms(1);
    POWER_LED4 = LED7_OFF;
    
    LED7_DataOut(Led7_Font[chuc]);
    POWER_LED5 = LED7_ON;
    delay_ms(1);
    POWER_LED5 = LED7_OFF;
    
    LED7_DataOut(Led7_Font[dv]);
    POWER_LED6 = LED7_ON;
    delay_ms(1);
    POWER_LED6 = LED7_OFF;
} 

/*void LED7_Display_Digit1(uint16_t digit)
{
    if(digit< 10000) LED7_Display_1_Dot1(digit);
    else 
    {
        digit = digit/10;
        LED7_Display_1_Dot2(digit);
    }
}*/

void LED7_Display_Digit2(uint32_t digit)
{
    if(digit< 10000) LED7_Display_2_Dot1(digit);
    else 
    {
        digit = digit/10;
        LED7_Display_2_Dot2(digit);
    }
}

void LED7_Display_Er(int8_t val)
{
  	if(val<0)
	{
		LED7_DataOut(0xBF);
		POWER_LED3 = LED7_ON;
		delay_ms(1);
		POWER_LED3 = LED7_OFF;
	}
	else
	{
		LED7_DataOut(0xFF);
		POWER_LED3 = LED7_ON;
		delay_ms(1);
		POWER_LED3 = LED7_OFF;
	}
    
	LED7_DataOut(Led7_Font[abs(val)/100]);
	POWER_LED4 = LED7_ON;
	delay_ms(1);
	POWER_LED4 = LED7_OFF;
		
    LED7_DataOut(Led7_Font[abs(val)%100/10]);
    POWER_LED5 = LED7_ON;
    delay_ms(1);
    POWER_LED5 = LED7_OFF;
    
    LED7_DataOut(Led7_Font[abs(val)%100%10]);
    POWER_LED6 = LED7_ON;
    delay_ms(1);
    POWER_LED6 = LED7_OFF;
}

/*------------------------------KET THUC FILE-------------------------------
 ______________________________MinhHa R&D Temp______________________________*/