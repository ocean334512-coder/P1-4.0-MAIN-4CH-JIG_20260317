#ifndef UART_H_
#define UART_H_

#include "config.h"



void Mcu_Uart_Initialize(void);
void Mcu_Uart1_Tx_Byte(uint8_t data);
void Mcu_Uart1_Tx_Str_len(uint8_t *data, uint16_t len);
void Mcu_Uart1_Tx_String(uint8_t *data);

#endif /* UART_H_ */