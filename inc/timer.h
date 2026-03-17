#ifndef TIMER_H_
#define TIMER_H_

#include "config.h"


#define TIMER0			0
#define TIMER1			1
#define TIMER2			2
#define TIMER3			3
#define TIMER4			4
#define TIMER5			5


void Mcu_Timer_Initialize(void);
void Mcu_Timer_Int_Enable(uint8_t select);
void Mcu_Timer_Int_Disable(uint8_t select);
void Mcu_Timer_Int_Flag_Clear(uint8_t select);


#endif /* TIMER_H_ */