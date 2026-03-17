#ifndef MISC_H_
#define MISC_H_

#include "config.h"

#define BOARD_STATUS	1
#define MCU_STATUS		2
void Led_Control_On(uint8_t select);
void Led_Control_Off(uint8_t select);
void Led_Control_Toggle(uint8_t select);

#define LATCH_SW_LE_1	1
#define LATCH_SW_LE_2	2
#define LATCH_SW_LE_3	3
#define LATCH_SW_LE_4	4
void Latch_Set(uint8_t level, uint8_t num);
uint8_t Latch_Read(uint8_t num);
uint8_t Latch_Read_All(uint8_t num);
void Latch_In_Set(void);
uint8_t Latch_In_Read(uint8_t num);
uint8_t Latch_In_Read_All(uint8_t num);


#endif /* MISC_H_ */ 