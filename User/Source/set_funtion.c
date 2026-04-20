#include "set_funtion.h"

__no_init uint8_t mode_ROM @0x4000;
__no_init int16_t error_ROM	@0x4001;
//extern uint32_t timer_1ms_A, timer_1ms_B, timer_1ms_C;
//extern uint8_t flag_sensor1, flag_sensor2, flag_sensor3;
//extern uint8_t dem, dem_A, mode;
//
//extern int8_t error_RAM ;
//extern uint16_t timer_1ms;
uint8_t mode = 0;
uint8_t str[17];
uint8_t tmp = 0;
uint32_t count_A;
uint32_t timer_1ms_A = 0, timer_1ms_B = 0, timer_1ms_C = 0, time_CK1 = 0;
uint8_t flag_sensor1 = 0, flag_sensor2 = 0, flag_sensor3 = 0, dem = 0;

int16_t error_RAM = 0;
extern uint16_t timer_1ms;

////////////////////////////////////////////////////////////////////////////////
#pragma vector = 5
__interrupt void EXT_PORTA(void)
{
    if((flag_sensor1 == 0)&&(flag_sensor2 == 0)&&(flag_sensor3 == 0))
    {
        dem++;
		//RELAY = ~RELAY;
    }
}
////////////////////////////////////////////////////////////////////////////////
#pragma vector = TIM2_OVR_UIF_vector
__interrupt void ISR_T2(void)
{
    TIM2_ClearFlag(TIM2_FLAG_UPDATE);
    count_A++;
    //if(count_A == 50000) 
    //{
        //count_A = 0;
        //dem_A++; 
    //}
    //CK1 = ~CK1;
    timer_1ms_A = count_A;// + 50000*dem_A;
    timer_1ms_B = count_A;// + 50000*dem_A;
    timer_1ms_C = count_A;// + 50000*dem_A;
    if(count_A == 99999) count_A = 0;
}
////////////////////////////////////////////////////////////////////////////////
#pragma vector = TIM1_OVR_UIF_vector
__interrupt void ISR_T1(void)
{
  	TIM1_ClearFlag(TIM1_FLAG_UPDATE);
	CK1 = ~CK1;
	CK10 = ~CK10;
	CK50 = ~CK50;
    STT = ~STT;
}

////////////////////////////////////////////////////////////////////////////////
void read_mode(void)
{
    //static uint8_t mode = 0;
    if(MODE == PRESS)
    {
        delay_ms(20);
        if(MODE == PRESS)
        {
            while(MODE == PRESS);
            mode++;
            if(mode == 4) mode = 0;
            mode_ROM = mode;
        }
    }
    //return mode;
}
////////////////////////////////////////////////////////////////////////////////
void read_sensor(void)
{
    static uint8_t count1 = 0, count2 = 0, count3 = 0;
	static u8 timeSet = 0;
    
    read_mode();
	if(SET == PRESS)
	{
		delay_ms(20);
		if(SET == PRESS)
		{
		  	while(SET == PRESS) 
			{
				timeSet++;
				delay_ms(100);
				if(timeSet >= 20)
				CK1 = CK10 = CK50 = STT = ON;
			}
			if(timeSet >= 20)
			{
				timeSet = 0;
				TIM1_Cmd(ENABLE);
				set_Error();
			}
			else timeSet = 0;
		}
	}
    switch(mode)
    {
        case 0:
        {
            CK1 = ON;
            CK10 = CK50 = STT = OFF;
            RELAY = ON;
            flag_sensor2 = flag_sensor3 = 0;
            count2 = count3 = 0;
            /*if((INPUT1 == 1)&&(flag_sensor1 == 0))
            {
                while(INPUT1 == 1);
                //delay_ms(20);
                dem++;
            }*/
            if(dem == 2) TIM2_Cmd(ENABLE);
            if(dem>=3) 
            {
                 //TIM2_Cmd(DISABLE);
                 //flag_sensor1 = 1;
                 count1 = 1;
                 dem = 2;
                 time_CK1 = timer_1ms_A;
                 count_A = 0;
                 //TIM2_Cmd(ENABLE);
            }
            LED7_Display_1(count1);
            LED7_Display_Digit2(time_CK1);
            timer_1ms_B = 0;
            timer_1ms_C = 0;
            break;
        }
        case 1:
        {
            CK10 = ON;
            CK1 = CK50 = STT = OFF;
            RELAY = ON;
            flag_sensor1 = flag_sensor3 = 0;
            count1 = count3 = 0;
            /*if((INPUT1 == 1)&&(flag_sensor2 == 0))
            {
                while(INPUT1 == 1);
                delay_ms(20);
                dem++;
            }*/
            if(dem == 2)  TIM2_Cmd(ENABLE);
            if(dem >= 3)
            {
                count2 = dem-2;
            }
            if(count2 >= 10)
            {
                TIM2_Cmd(DISABLE);
                flag_sensor2 = 1;
                dem = 0;
            }
            LED7_Display_1(count2);
            LED7_Display_Digit2(timer_1ms_B);
            timer_1ms_A = 0;
            timer_1ms_C = 0;
            break;
        }
        case 2:
        {
            CK50 = ON;
            CK10 = CK1 = STT = OFF;
            RELAY = ON;
            flag_sensor2 = flag_sensor1 = 0;
            count2 = count1 = 0;
            /*if((INPUT1 == 1)&&(flag_sensor3 == 0))
            {
                while(INPUT1 == 1);
                //delay_ms(20);
                dem++;
            }*/
            if(dem == 2)  TIM2_Cmd(ENABLE);
            if(dem >= 3)
            {
                count3 = dem - 2;
            }
            if(count3 >= 50)
            {
                TIM2_Cmd(DISABLE);
                flag_sensor3 = 1;
                dem = 0;
            }
            LED7_Display_1(count3);
            LED7_Display_Digit2(timer_1ms_C);
            timer_1ms_A = 0;
            timer_1ms_B = 0;
            break;
        }
        case 3:
        {
            STT = ON;
            CK1 = CK10 = CK50 = OFF;
            RELAY = ON;
            if(INPUT2 == 0)
            {
              flag_sensor1 = flag_sensor2 = flag_sensor3 = 0;
              dem = 0;
              while(INPUT2 ==0)
              {
                LED7_Display_1(0);
                LED7_Display_Digit2(timer_1ms_C);
              }
              TIM2_Cmd(ENABLE);
            }
            if(dem>=1)
            {
              TIM2_Cmd(DISABLE);
              flag_sensor1 = flag_sensor2 = flag_sensor3 = 1;
              dem = 0;
              count_A = 0;
            }
            LED7_Display_1(0);
            LED7_Display_Digit2(timer_1ms_C);
            break;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
void read_ROM(void)
{
	mode = mode_ROM;
	error_RAM = error_ROM;
	timer_1ms = 1000+ error_RAM;
}
////////////////////////////////////////////////////////////////////////////////
u8 _set(void)
{
	if(SET == PRESS)
	{
		delay_ms(20);
		if(SET == PRESS)
		{
			while(SET == PRESS);
			return PRESS;
		}	
	}
	return NOT_PRESS;
}
////////////////////////////////////////////////////////////////////////////////
u8 _up(void)
{
	if(UP == PRESS)
	{
		delay_ms(20);
		if(UP == PRESS)
		{
			while(UP == PRESS);
			return PRESS;
		}	
	}
	return NOT_PRESS;
}
////////////////////////////////////////////////////////////////////////////////
u8 _down(void)
{
	if(DOWN == PRESS)
	{
		delay_ms(20);
		if(DOWN == PRESS)
		{
			while(DOWN == PRESS);
			return PRESS;
		}
	}
	return NOT_PRESS;
}
////////////////////////////////////////////////////////////////////////////////
void set_Error(void)
{
	u8 flagRun = 1;
	while(flagRun)
	{
	  	
		if(_set() == PRESS)
		{
			TIM1_Cmd(DISABLE);
			flagRun = 0;
			CK1 = CK10 = CK50 = OFF;
			error_ROM = error_RAM;
		}
		else if(_up() == PRESS)
		{
			if(++error_RAM >= 250) error_RAM = 0;
		} 
		else if(_down() == PRESS)
		{
			if(error_RAM-- == -250) error_RAM = 0;
		}
		LED7_Display_Er(error_RAM);
	}
}
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////