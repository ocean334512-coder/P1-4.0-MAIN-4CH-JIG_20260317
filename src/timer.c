#include "timer.h"



void Mcu_Timer_Initialize(void)
{
	// 8-Bit
	// Timer 0, 0.1ms
	TCCR0A = 0x02;		// CTC Mode, No PWM Output
	TCCR0B = 0x03;		// Prescaler Set 64
	OCR0A = 24;			// 16Mhz / 64 / (1+24) = 10000hz = 0.1ms
	TCNT0 = 0;			// Clear Timer/Counter0
	TIMSK0 = 0x02;		// Timer0 Match A Interrupt Enable
	TIFR0 = 0x02;		// Timer0 Match A Interrupt Flag Clear
	// Timer 2, 1ms
	TCCR2A = 0x02;		// CTC Mode, No PWM Output
	TCCR2B = 0x05;		// Prescaler Set 128
	OCR2A = 124;		// 16Mhz / 128 / (1+124) = 1000hz = 1ms
	TCNT2 = 0;			// Clear Timer/Counter2
	TIMSK2 = 0x02;		// Timer2 Match A Interrupt Enable
	TIFR2 = 0x02;		// Timer2 Match A Interrupt Flag Clear
	// 16-Bit
	// Timer 1, 10ms
	TCCR1A = 0x0A;		// CTC Mode, No PWM Output
	TCCR1B = 0x1A;		// Prescaler Set 256 
	TCCR1C = 0x00;
	// Timer 3, 100ms
	TCCR3A = 0x00;		// CTC Mode, No PWM Output
	TCCR3B = 0x0C;		// Prescaler Set 256
	TCCR3C = 0x00;
	OCR3A  = 6249;		// 16Mhz / 256 / (1+6249) = 10hz = 100ms
	TCNT3  = 0;			// Clear Timer/Counter3
	TIMSK3 = 0x02;		// Timer3 Match A Interrupt Enable
	TIFR3 = 0x02;		// Timer3 Match A Interrupt Flag Clear
	// Timer 4, 100ms
	TCCR4A = 0x0A;     	// Normal Mode
	TCCR4B = 0x1A;      // Prescaler = 1024 (14.7456Mhz / 1024 = 14400)
	TCCR4C = 0x00;
	// Timer 5, 1000ms
	TCCR5A = 0x00;		// CTC Mode, No PWM Output
	TCCR5B = 0x0D;		// Prescaler Set 1024
	TCCR5C = 0x00;
	OCR5A  = 15624;		// 16Mhz / 1024 / (1+15624) = 1hz = 1000ms
	TCNT5  = 0;			// Clear Timer/Counter5
	TIMSK5 = 0x02;		// Timer5 Match A Interrupt Enable
	TIFR5 = 0x02;		// Timer5 Match A Interrupt Flag Clear
}

void Mcu_Timer_Int_Enable(uint8_t select)
{
	switch(select)
	{
		case TIMER0:
			TCNT0 = 0;
			TCCR0B |= 0x03;
		break;
		case TIMER2:
			TCNT2 = 0;
			TCCR2B |= 0x05;
		break;
		case TIMER1:
			TCNT1 = 0;
			TCCR1B |= 0x1A;
		break;
		case TIMER3:
			TCNT3 = 0;
			TCCR3B |= 0x0C;
		break;
		case TIMER4:
			TCNT4 = 0;
			TCCR4B |= 0x0C;
		break;
		case TIMER5:
			TCNT5 = 0;
			TCCR5B |= 0x0D;
		break;
		default:break;
	}
}


void Mcu_Timer_Int_Disable(uint8_t select)
{
	switch(select)
	{
		case TIMER0:
			TCCR0B &= ~(0x03);
		break;
		case TIMER2:
			TCCR2B &= ~(0x05);
		break;
		case TIMER1:
			TCCR1B &= ~(0x1A);
		break;
		case TIMER3:
			TCCR3B &= ~(0x0C);
		break;
		case TIMER4:
			TCCR4B &= ~(0x0C);
		break;
		case TIMER5:
			TCCR5B &= ~(0x0D);
		break;
		default:break;
	}
}


void Mcu_Timer_Int_Flag_Clear(uint8_t select)
{
	switch(select)
	{
		case TIMER0:
			TIFR0 |= 0x02;
		break;
		case TIMER2:
			TIFR2 |= 0x02;
		break;
		case TIMER1:
			TIFR1 |= 0x02;
		break;
		case TIMER3:
			TIFR3 |= 0x02;
		break;
		case TIMER4:
			TIFR4 |= 0x02;
		break;
		case TIMER5:
			TIFR5 |= 0x02;
		break;
		default:break;
	}
}