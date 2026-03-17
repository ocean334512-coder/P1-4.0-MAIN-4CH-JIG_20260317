#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#include "config.h"
#include "function.h"
#include "gpio.h"
#include "uart.h"
#include "timer.h"
#include "misc.h"
#include "task.h"
#include "buzzer.h"

const uint8_t FW_Version[5] = {24, 3, 22, 1, 0}; // YY.MM.DD.V_H.V_L(Year. Month, Day, Version_H, Version_L)

///////////////////////////////////////////////////////////////////////////////////////
uint8_t rx_buf[100];
uint8_t rbuf[100];
uint8_t tx_buf[100];
uint16_t rx_cnt;

struct m_uart1_Buf{
	uint8_t error;
	uint8_t time;
	uint8_t receive;
}m_uart1;
///////////////////////////////////////////////////////////////////////////////////////

volatile mcuBuf m_McuInfo;

volatile uint8_t status_led = 0;
volatile uint8_t mcu_led = 0;
volatile uint8_t uart_out = 0;

volatile uint8_t flag_100ms = OFF;
volatile uint8_t button_status = 0;
volatile uint8_t press_status = 0;

void Mcu_Initialize(void);
void Hardware_Initialize(void);
void Uart_Reset(void);
//void Button_Run(uint8_t button_status);

uint8_t t_loop;
volatile uint8_t array_in[20] = {0};
volatile uint8_t pos_in = 0;
extern volatile uint8_t detect_device;

int main(void)
{
	Mcu_Initialize();
	
	Hardware_Initialize();
	
	Send_To_Pc_Protocol(0, 0, 5, (uint8_t*)FW_Version);
	
	sei();
	flag_100ms = ON;
	
	while (1)
	{	
// 		if(Input_Check(3) == LOW)
// 		{
// 		nop();
// 		nop();
// 		Switch_Set(OFF, 12); Switch_Set(OFF, 13);
// 		_delay_ms(1000);
// 		Switch_Set(OFF, 11);
// 		_delay_ms(1000);
// 		Switch_Set(ON, 9); Switch_Set(OFF, 10);
// 		_delay_ms(1000);
// 			USB_Cylinder_Control(OFF);
// //			Pin_Cylinder_Control(OFF);
// 			Press_Cylinder_Control(OFF);
// 			Jig_Cylinder_Control(OFF);
// 			m_McuInfo.Tester.status = TESTER_STATUS_IDLE;
// 			//m_McuInfo.Tester.status = TESTER_STATUS_STOP;
// 			
// 			//Send_To_Pc_Protocol(cmd, item, 0, NULL);
// 		}
		//button_status = Button_Run(button_status);	
		if(m_McuInfo.Tester.status == TESTER_STATUS_ERROR)
		{
			;
		}
		else if(m_McuInfo.Tester.status == TESTER_STATUS_RESULT)
		{
			if((Product_Detect() & CHECK_CH_1) == 0) Result_Led_Off(1);
			if((Product_Detect() & CHECK_CH_2) == 0) Result_Led_Off(2);
			if((Product_Detect() & CHECK_CH_3) == 0) Result_Led_Off(3);
			if((Product_Detect() & CHECK_CH_4) == 0) Result_Led_Off(4);
			
			if(Product_Detect() == CHECK_CH_NONE) 
			{
				_delay_ms(300);
				m_McuInfo.Tester.status = TESTER_STATUS_IDLE;
			}
		}
		else if(m_McuInfo.Tester.status == TESTER_STATUS_STOP)
		{
			Cylinder_Set(OFF);
			m_McuInfo.Tester.status = TESTER_STATUS_IDLE;
		}
		else if(m_McuInfo.Tester.status == TESTER_STATUS_IDLE || m_McuInfo.Tester.status == TESTER_STATUS_START || m_McuInfo.Tester.status == TESTER_STATUS_STOP)
		{
			//volatile uint8_t a=0;
			if(flag_100ms == ON)
			{
				flag_100ms = OFF;
				
				button_status = Button_Run(button_status);
				
				//volatile uint8_t a=0;
		
			}
			if(m_uart1.receive == ON)
			{
				m_uart1.receive = OFF;

				Cmd_Run(rx_buf[5], rx_buf[6], &rx_buf[7]);
			}
		}
		else
		{
			;
		}
		_delay_ms(1);
	}
}


void Mcu_Initialize(void)
{
	Mcu_Gpio_Initialize();
	Mcu_Timer_Initialize();
	Mcu_Uart_Initialize();
	
	Mcu_Timer_Int_Disable(TIMER0);
	Mcu_Timer_Int_Disable(TIMER1);
	Mcu_Timer_Int_Disable(TIMER2);
	Mcu_Timer_Int_Enable(TIMER3);
	Mcu_Timer_Int_Disable(TIMER4);
	Mcu_Timer_Int_Disable(TIMER5);
}


void Hardware_Initialize(void)
{
	m_McuInfo.Tester.status = TESTER_STATUS_IDLE;
	Buzzer_Power_On_Alternate();

	//Buzzer_Power_On();
	
	Led_Control_On(BOARD_STATUS);
	Led_Control_On(MCU_STATUS);
	
	Cylinder_Set(OFF);
	
	//USB_Cylinder_Control(OFF);
	//Pin_Cylinder_Control(OFF);
	//Press_Cylinder_Control(OFF);
	//Jig_Cylinder_Control(OFF);
	//Jig_Cylinder_Control(OFF);
	
	sei();
	nop();
	nop();
	
	Result_Led_Display_Clear(ON);
	_delay_ms(300);
	Result_Led_Display_Clear(OFF);
	_delay_ms(300);
	Result_Led_Display_Clear(ON);
	_delay_ms(300);
	Result_Led_Display_Clear(OFF);
	_delay_ms(300);
	Result_Led_Display_Clear(ON);
	_delay_ms(300);
	Result_Led_Display_Clear(OFF);
	_delay_ms(300);
}


void Uart_Reset(void)
{
	rx_cnt = 0;
	memset(rbuf, 0, sizeof(rbuf));
}


ISR(USART1_RX_vect)
{
	uint8_t crc = 0;
	uint16_t len = 0;
	
	m_uart1.time = ON;
	
	rbuf[rx_cnt++] = UDR1;
	
	len = (((uint16_t)rbuf[3] << 8) | rbuf[4]) + 5;
	
	if(rx_cnt > len)
	{
		m_uart1.time = OFF;
		rx_cnt = 0;
		
		crc = Crc_Check(&rbuf[5], len-5);
		
		if(rbuf[len] == crc)
		{
			memset(rx_buf,    0, sizeof(rx_buf));
			memcpy(rx_buf, rbuf, sizeof(rbuf));
			memset(rbuf,	  0, sizeof(rbuf));
			
			m_uart1.receive = ON;
		}
	}
}


ISR(TIMER3_COMPA_vect)
{
	nop();
	nop();
	flag_100ms = ON;
	
	switch(m_McuInfo.Tester.status)
	{
		case TESTER_STATUS_IDLE:
		{
			if(++status_led >= 5)
			{
				status_led = 0;
				Led_Control_Toggle(BOARD_STATUS);
			}
			Result_Led_Idle_Run();
		}break;
		case TESTER_STATUS_START:
		{
			if(++status_led >= 5)
			{
				status_led = 4;
				Led_Control_Toggle(BOARD_STATUS);
			}
			Result_Led_Test_Run();
		}break;
		case TESTER_STATUS_ERROR:
		{
			Result_Led_Error();
		}break;
		default:break;
	}

	if(++mcu_led >= 5)
	{
		mcu_led = 0;
		Led_Control_Toggle(MCU_STATUS);
	}
	if(m_uart1.time == ON)
	{
		nop();
		if(++uart_out >= 3)
		{
			m_uart1.time = OFF;
			mcu_led = 0;
			Uart_Reset();
		}
	}
	else uart_out = 0;
}