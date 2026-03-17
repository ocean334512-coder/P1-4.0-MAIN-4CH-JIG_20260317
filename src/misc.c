#include "misc.h"


volatile uint8_t LatchOutStatus[2] = {0};
volatile uint8_t LatchInStatus[3] = {0};


void Led_Control_On(uint8_t select)
{
	switch(select)
	{
		case BOARD_STATUS:	CTL_LED_BD_STATUS = HIGH;	break;
		case MCU_STATUS:	CTL_LED_MCU = HIGH;			break;
		default:break;
	}
}


void Led_Control_Off(uint8_t select)
{
	switch(select)
	{
		case BOARD_STATUS:	CTL_LED_BD_STATUS = LOW;	break;
		case MCU_STATUS:	CTL_LED_MCU = LOW;			break;
		default:break;
	}
}


void Led_Control_Toggle(uint8_t select)
{
	switch(select)
	{
		case BOARD_STATUS:	CTL_LED_BD_STATUS ^= 1;		break;
		case MCU_STATUS:	CTL_LED_MCU ^= 1;			break;
		default:break;
	}
}


void Latch_Set(uint8_t level, uint8_t num)
{
	if(level == HIGH)
	{
		LatchOutStatus[(num-1)/8] |= (1 << ((num-1)%8));
		CTL_573_O_DATA = LatchOutStatus[(num-1)/8];
	}
	else
	{
		LatchOutStatus[(num-1)/8] &= ~(1 << ((num-1)%8));
		CTL_573_O_DATA = LatchOutStatus[(num-1)/8];
	}
	
	_delay_us(1);

	switch((num-1)/8+1)
	{
		case LATCH_SW_LE_1: CTL_573_O_LE_1 = HIGH; _delay_us(1); CTL_573_O_LE_1 = LOW; break;
		case LATCH_SW_LE_2: CTL_573_O_LE_2 = HIGH; _delay_us(1); CTL_573_O_LE_2 = LOW; break;
		default: break;
	}
}


uint8_t Latch_Read(uint8_t num)
{
	if(num > 0)
	{
		num = num - 1;
		
		if(LatchOutStatus[num/8] & (1 << (num % 8))) return 1;
	}
	
	return 0;
}


uint8_t Latch_Read_All(uint8_t num)
{
	return LatchOutStatus[num];
}


void Latch_In_Set(void)
{
	uint8_t loop;
	
	for(loop = 0; loop < 3; loop++)
	{
		CTL_573_I_OE_1 = HIGH;
		CTL_573_I_OE_2 = HIGH;
		CTL_573_I_OE_3 = HIGH;
		
		switch(loop+1)
		{
			case LATCH_SW_LE_1: CTL_573_I_OE_1 = LOW; break;
			case LATCH_SW_LE_2: CTL_573_I_OE_2 = LOW; break;
			case LATCH_SW_LE_3: CTL_573_I_OE_3 = LOW; break;
			default: break;
		}
		
		_delay_us(10);
		
		LatchInStatus[loop] = CTL_573_I_DATA;
	}
	
	CTL_573_I_OE_1 = HIGH;
	CTL_573_I_OE_2 = HIGH;
	CTL_573_I_OE_3 = HIGH;
}


uint8_t Latch_In_Read(uint8_t num)
{
	if(1 <= num && num <= 24)
	{
		num = num - 1;
		
		if(LatchInStatus[num/8] & (1 << (num % 8))) return 1;
	}
	
	return 0;
}


uint8_t Latch_In_Read_All(uint8_t num)
{
	return LatchInStatus[num];
}