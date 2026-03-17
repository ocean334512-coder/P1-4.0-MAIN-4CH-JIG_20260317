#ifndef CONFIG_H_
#define CONFIG_H_

#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/eeprom.h>
#include <util/delay.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct
{
	unsigned bit0: 1;
	unsigned bit1: 1;
	unsigned bit2: 1;
	unsigned bit3: 1;
	unsigned bit4: 1;
	unsigned bit5: 1;
	unsigned bit6: 1;
	unsigned bit7: 1;
} BYTE_BITFIELD;


// Data Direction
#define DDrA	(*((volatile BYTE_BITFIELD*)(&DDRA)))
#define DDrB	(*((volatile BYTE_BITFIELD*)(&DDRB)))
#define DDrC	(*((volatile BYTE_BITFIELD*)(&DDRC)))
#define DDrD	(*((volatile BYTE_BITFIELD*)(&DDRD)))
#define DDrE	(*((volatile BYTE_BITFIELD*)(&DDRE)))
#define DDrF	(*((volatile BYTE_BITFIELD*)(&DDRF)))
#define DDrG	(*((volatile BYTE_BITFIELD*)(&DDRG)))
#define DDrH	(*((volatile BYTE_BITFIELD*)(&DDRH)))
#define DDrJ	(*((volatile BYTE_BITFIELD*)(&DDRJ)))
#define DDrK	(*((volatile BYTE_BITFIELD*)(&DDRK)))
#define DDrL	(*((volatile BYTE_BITFIELD*)(&DDRL)))

// Output Port
#define PortA	(*((volatile BYTE_BITFIELD*)(&PORTA)))
#define PortB	(*((volatile BYTE_BITFIELD*)(&PORTB)))
#define PortC	(*((volatile BYTE_BITFIELD*)(&PORTC)))
#define PortD	(*((volatile BYTE_BITFIELD*)(&PORTD)))
#define PortE	(*((volatile BYTE_BITFIELD*)(&PORTE)))
#define PortF	(*((volatile BYTE_BITFIELD*)(&PORTF)))
#define PortG	(*((volatile BYTE_BITFIELD*)(&PORTG)))
#define PortH	(*((volatile BYTE_BITFIELD*)(&PORTH)))
#define PortJ	(*((volatile BYTE_BITFIELD*)(&PORTJ)))
#define PortK	(*((volatile BYTE_BITFIELD*)(&PORTK)))
#define PortL	(*((volatile BYTE_BITFIELD*)(&PORTL)))

// Input Port
#define PinA	(*((volatile BYTE_BITFIELD*)(&PINA)))
#define PinB	(*((volatile BYTE_BITFIELD*)(&PINB)))
#define PinC	(*((volatile BYTE_BITFIELD*)(&PINC)))
#define PinD	(*((volatile BYTE_BITFIELD*)(&PIND)))
#define PinE	(*((volatile BYTE_BITFIELD*)(&PINE)))
#define PinF	(*((volatile BYTE_BITFIELD*)(&PINF)))
#define PinG	(*((volatile BYTE_BITFIELD*)(&PING)))
#define PinH	(*((volatile BYTE_BITFIELD*)(&PINH)))
#define PinJ	(*((volatile BYTE_BITFIELD*)(&PINJ)))
#define PinK	(*((volatile BYTE_BITFIELD*)(&PINK)))
#define PinL	(*((volatile BYTE_BITFIELD*)(&PINL)))


#define 	nop() 			asm volatile("nop")

#define		SUCCESS			1
#define		ERROR			0

#define		HIGH			1
#define		LOW				0

#define		DOUT			1
#define		DIN				0

#define		ON				1
#define		OFF				0

#define		CRC_KEY			0x55

#define		CONNECT			1
#define		DISCONNECT		0

#define		CHECK			1
#define		NONE			0

#define		ENABLE			1
#define		DISALBE			0



// MCU Pin Define
// PortA
#define		PIN_LATCH_O_IN_0		(1 << 0)    // [Output]74HC573 - Data Input 0
#define		PIN_LATCH_O_IN_1		(1 << 1)    // [Output]74HC573 - Data Input 1
#define		PIN_LATCH_O_IN_2		(1 << 2)    // [Output]74HC573 - Data Input 2
#define		PIN_LATCH_O_IN_3		(1 << 3)    // [Output]74HC573 - Data Input 3
#define		PIN_LATCH_O_IN_4		(1 << 4)    // [Output]74HC573 - Data Input 4
#define		PIN_LATCH_O_IN_5		(1 << 5)    // [Output]74HC573 - Data Input 5
#define		PIN_LATCH_O_IN_6		(1 << 6)    // [Output]74HC573 - Data Input 6
#define		PIN_LATCH_O_IN_7		(1 << 7)    // [Output]74HC573 - Data Input 7
// PortB
#define		PIN_LED_STATUS			(1 << 5)    // [Output]
#define		PIN_BUZ_PWM				(1 << 7)    // [Output]
#define		PIN_BUZ_HIGH			(1 << 6)    // [Output]
// PortC
#define		PIN_LATCH_O_LE_1		(1 << 0)    // [Output]74HC573
#define		PIN_LATCH_O_LE_2		(1 << 1)    // [Output]74HC573
// PortE
#define		PIN_LATCH_I_IN_0		(1 << 0)    // [Input]74HC573
#define		PIN_LATCH_I_IN_1		(1 << 1)    // [Input]74HC573
#define		PIN_LATCH_I_IN_2		(1 << 2)    // [Input]74HC573
#define		PIN_LATCH_I_IN_3		(1 << 3)    // [Input]74HC573
#define		PIN_LATCH_I_IN_4		(1 << 4)    // [Input]74HC573
#define		PIN_LATCH_I_IN_5		(1 << 5)    // [Input]74HC573
#define		PIN_LATCH_I_IN_6		(1 << 6)    // [Input]74HC573
#define		PIN_LATCH_I_IN_7		(1 << 7)    // [Input]74HC573
// PortF
#define		PIN_RES_SW2				(1 << 2)	// [Output]
#define		PIN_RES_SW1				(1 << 3)	// [Output]
// PortG
#define		PIN_LED_MCU				(1 << 5)	// [Output]LED - MCU
// PortJ
#define		PIN_LATCH_I_LE_1		(1 << 0)    // [Output]74HC573
#define		PIN_LATCH_I_LE_2		(1 << 1)    // [Output]74HC573
#define		PIN_LATCH_I_LE_3		(1 << 2)    // [Output]74HC573
#define		PIN_LATCH_I_OE_1		(1 << 4)    // [Output]74HC573
#define		PIN_LATCH_I_OE_2		(1 << 5)    // [Output]74HC573
#define		PIN_LATCH_I_OE_3		(1 << 6)    // [Output]74HC573
// PortK
#define		PIN_ADC					(1 << 0)    // 



// IC Data_Bus & Control Define
// LED
#define		CTL_LED_BD_STATUS		PortB.bit5
#define		CTL_LED_MCU				PortG.bit5
// 74HC573
#define		CTL_573_O_DATA			PORTA
#define		CTL_573_O_LE_1			PortC.bit0
#define		CTL_573_O_LE_2			PortC.bit1
#define		CTL_573_I_DATA			PINE
#define		CTL_573_I_LE_1			PortJ.bit0
#define		CTL_573_I_LE_2			PortJ.bit1
#define		CTL_573_I_LE_3			PortJ.bit2
#define		CTL_573_I_OE_1			PortJ.bit4
#define		CTL_573_I_OE_2			PortJ.bit5
#define		CTL_573_I_OE_3			PortJ.bit6
// Buzzer
#define		CTL_BUZ_HGIH			PortB.bit6
#define		CTL_BUZ_PWM				ICR1
// Res Switch
#define		PIN_RES_SW2				(1 << 2)	// [Output]
#define		PIN_RES_SW1				(1 << 3)	// [Output]


#define		TESTER_STATUS_IDLE		0
#define		TESTER_STATUS_START		1
#define		TESTER_STATUS_STOP		2
#define		TESTER_STATUS_RESULT	3
#define		TESTER_STATUS_ERROR		99
typedef struct{
	//////////////////////////////////////////////////////////////////////////
	struct{
		uint8_t status;		// Tester status(0:stop, 1:testing..., 2:error)
	}Tester;
	//////////////////////////////////////////////////////////////////////////
	struct{
		uint8_t status;
		uint8_t sot;
		uint8_t eot;
		uint8_t ts_flag;
		uint8_t te_flag;
	}Signal;
	//////////////////////////////////////////////////////////////////////////
	struct{
		uint8_t set;		// Calibration Check
		float gain[1];
		float offset[1];
	}Cal;
	//////////////////////////////////////////////////////////////////////////
}mcuBuf;
extern volatile mcuBuf m_McuInfo;

#endif /* CONFIG_H_ */