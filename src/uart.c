#include "uart.h"



void Mcu_Uart_Initialize(void)
{
	// Uart1 (PC, 115200bps)
	UCSR1A = (1 << U2X1);
	UCSR1B = (1 << RXCIE1) | (1 << RXEN1) | (1 << TXEN1);
	UCSR1C = (1 << UCSZ11) | (1 << UCSZ10);
	UBRR1 = 16;
}


void Mcu_Uart1_Tx_Byte(uint8_t data)
{
	while(!(UCSR1A & (1 << UDRE1)));
		UDR1 = data;
}


void Mcu_Uart1_Tx_Str_len(uint8_t *data, uint16_t len)
{
	while(len--)
	{
		while(!(UCSR1A & (1 << UDRE1)));
		UDR1 = *data++;						
	}
}


void Mcu_Uart1_Tx_String(uint8_t *data)
{
	while(*data != '\0')
	{
		Mcu_Uart1_Tx_Byte(*data++);
	}
}