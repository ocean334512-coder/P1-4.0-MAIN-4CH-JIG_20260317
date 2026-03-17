#include "adc.h"



void Mcu_Adc_Initialize(void)
{
	ADCSRA |= (1 << ADPS0) | (1 << ADPS1) | (1 << ADPS2);
	ADCSRB |= (1 << MUX5);
	ADCSRA |= (1 << ADEN);
}


uint16_t Mcu_Adc_Read(uint8_t ch)
{
	ADMUX &= 0xF0;
	ADMUX |= ch;
	
	ADCSRA |= (1 << ADSC);
	while(ADCSRA & (1 << ADSC));
	
	return ADCW;
}