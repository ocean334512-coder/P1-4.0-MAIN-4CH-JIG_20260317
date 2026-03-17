#include "gpio.h"



void Mcu_Gpio_Initialize(void)
{
	// I/O Direction
	DDRA |=  (PIN_LATCH_O_IN_0 | PIN_LATCH_O_IN_1 | PIN_LATCH_O_IN_2 | PIN_LATCH_O_IN_3 | PIN_LATCH_O_IN_4 | PIN_LATCH_O_IN_5 | PIN_LATCH_O_IN_6 | PIN_LATCH_O_IN_7);
	
	DDRB |=  (PIN_LED_STATUS | PIN_BUZ_PWM | PIN_BUZ_HIGH);
	
	DDRC |=  (PIN_LATCH_O_LE_1 | PIN_LATCH_O_LE_2);
	
	DDRE &= ~(PIN_LATCH_I_IN_0 | PIN_LATCH_I_IN_1 | PIN_LATCH_I_IN_2 | PIN_LATCH_I_IN_3 | PIN_LATCH_I_IN_4 | PIN_LATCH_I_IN_5 | PIN_LATCH_I_IN_6 | PIN_LATCH_I_IN_7);
	
	DDRF |=  (PIN_RES_SW2 | PIN_RES_SW1);
	
	DDRG |=  (PIN_LED_MCU);
	
	DDRJ |=  (PIN_LATCH_I_LE_1 | PIN_LATCH_I_LE_2 | PIN_LATCH_I_LE_3 | PIN_LATCH_I_OE_1 | PIN_LATCH_I_OE_2 | PIN_LATCH_I_OE_3);
	
	// I/O Output
	PORTA &= ~(PIN_LATCH_O_IN_0 | PIN_LATCH_O_IN_1 | PIN_LATCH_O_IN_2 | PIN_LATCH_O_IN_3 | PIN_LATCH_O_IN_4 | PIN_LATCH_O_IN_5 | PIN_LATCH_O_IN_6 | PIN_LATCH_O_IN_7);
	
	PORTB |=  (PIN_LED_STATUS | PIN_BUZ_PWM);
	PORTB &= ~(PIN_BUZ_HIGH);
	
	PORTC &= ~(PIN_LATCH_O_LE_1 | PIN_LATCH_O_LE_2);
	
	PORTE |=  (PIN_LATCH_O_IN_0 | PIN_LATCH_I_IN_1 | PIN_LATCH_I_IN_2 | PIN_LATCH_I_IN_3 | PIN_LATCH_I_IN_4 | PIN_LATCH_I_IN_5 | PIN_LATCH_I_IN_6 | PIN_LATCH_I_IN_7);
	
	PORTF &= ~(PIN_RES_SW2 | PIN_RES_SW1);
	
	PORTG |=  (PIN_LED_MCU);
	
	PORTJ |=  (PIN_LATCH_I_LE_1 | PIN_LATCH_I_LE_2 | PIN_LATCH_I_LE_3);
	PORTJ &= ~(PIN_LATCH_I_OE_1 | PIN_LATCH_I_OE_2 | PIN_LATCH_I_OE_3);
	
	//PORTK &= ~(PIN_ADC_CH_1 | PIN_ADC_CH_2 | PIN_ADC_CH_3 | PIN_ADC_CH_4);
}


void Mcu_Gpio_Int_Enable(uint8_t select)
{
	switch(select)
	{

		break;
		default:break;
	}
}


void Mcu_Gpio_Int_Disable(uint8_t select)
{
	switch(select)
	{

		break;
		default:break;
	}
}


void Mcu_Gpio_Int_Flag_Clear(uint8_t select)
{
	switch(select)
	{

		break;
		default:break;
	}
}