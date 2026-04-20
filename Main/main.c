/*****************************************************************************
  *Ten Tep          :     main.c
  *Ngay             :     24/12/2016
  *Tac Gia          :     MCA team
  *Cong Ty          :     MCA
  *Webside          :     mca.vn
  *Phien Ban        :     V1.0
  *Tom Tat          :     Lap trinh su dung GPIO trong STM8S105C4T6
  ******************************************************************************/

#include "main.h"
#include "var.h"

#if (__MAIN_H!=24122016)
    #error "Include Sai File main.h"
#endif

void main(void)
{
/********************************* SYSTEM *************************************/
    CLK_HSICmd(ENABLE);                        // Cho phep su dung nguon Clock HSI
    CLK_SYSCLKConfig(CLK_PRESCALER_HSIDIV1);   // Su dung nguon Clock co F = 16MHz  					
/*________________________________ GPIO ___________________________________*/
    GPIO_Configuration();
    EXTI_SetExtIntSensitivity(EXTI_PORT_GPIOA, EXTI_SENSITIVITY_RISE_ONLY);
	read_ROM();
/********************************* TIMER *************************************/
/*________________________________ TIMER1 ___________________________________*/ 
    TIM1_Configuration();
/*________________________________ TIMER2 ___________________________________*/
    TIM2_Configuration(timer_1ms);
/*________________________________ TIMER3 ___________________________________*/
    //TIM3_Configuration();

/*________________________________ TIMER4 ___________________________________*/
    //TIM4_Configuration();	
/********************************* UART2 **************************************/ 
    uart2_init();    
/********************************* IWDG ***************************************/   
    //IWDG_Configuration();
 
/********************************* EEPROM *************************************/   
    EEPROM_Configuration();   
/*_________________________________ USER _____________________________________*/
    enableInterrupts();
    
    while(1)
    {
        //CK1 = CK50 = CK10 = ON;
        //delay_ms(1000);
        //CK1 = CK50 = CK10 = OFF;
        //delay_ms(1000);
        //LED7_Display_Digit2(3456);
        read_sensor(); 
    }
}

/*------------------------------KET THUC FILE-------------------------------
 _________________________________MCA Team__________________________________*/ 