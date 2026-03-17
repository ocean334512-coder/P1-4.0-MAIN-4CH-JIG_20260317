#include "function.h"
#include "misc.h"
#include "timer.h"
#include "gpio.h"
#include "uart.h"

extern volatile uint8_t detect_device;

volatile uint16_t Timer2_count = 0;

void Switch_Initialize(void)
{
	uint16_t i;
	
	for(i = 1; i <= 16; i++)
	{
		Switch_Set(OFF, i);
	}
}


void Switch_Set(uint8_t onoff, uint8_t ch)
{
	switch(onoff)
	{
		case ON:
		{
			switch(ch)
			{
				case 1:  Latch_Set(HIGH, 1);	break;
				case 2:  Latch_Set(HIGH, 2);	break;
				case 3:  Latch_Set(HIGH, 3);	break;
				case 4:  Latch_Set(HIGH, 4);	break;
				case 5:  Latch_Set(HIGH, 5);	break;
				case 6:  Latch_Set(HIGH, 6);	break;
				case 7:  Latch_Set(HIGH, 7);	break;
				case 8:  Latch_Set(HIGH, 8);	break;
				case 9:  Latch_Set(HIGH, 9);	break;
				case 10: Latch_Set(HIGH, 10);	break;
				case 11: Latch_Set(HIGH, 11);	break;
				case 12: Latch_Set(HIGH, 12);	break;
				case 13: Latch_Set(HIGH, 13);	break;
				case 14: Latch_Set(HIGH, 14);	break;
				case 15: Latch_Set(HIGH, 15);	break;
				case 16: Latch_Set(HIGH, 16);	break;
			}break;
		}break;
		case OFF:
		{
			switch(ch)
			{
				case 1:  Latch_Set(LOW, 1);		break;
				case 2:  Latch_Set(LOW, 2);		break;
				case 3:  Latch_Set(LOW, 3);		break;
				case 4:  Latch_Set(LOW, 4);		break;
				case 5:  Latch_Set(LOW, 5);		break;
				case 6:  Latch_Set(LOW, 6);		break;
				case 7:  Latch_Set(LOW, 7);		break;
				case 8:  Latch_Set(LOW, 8);		break;
				case 9:  Latch_Set(LOW, 9);		break;
				case 10: Latch_Set(LOW, 10);	break;
				case 11: Latch_Set(LOW, 11);	break;
				case 12: Latch_Set(LOW, 12);	break;
				case 13: Latch_Set(LOW, 13);	break;
				case 14: Latch_Set(LOW, 14);	break;
				case 15: Latch_Set(LOW, 15);	break;
				case 16: Latch_Set(LOW, 16);	break;
			}break;
		}break;
		default:break;
	}
}


uint8_t Input_Check(uint8_t ch)
{
	uint8_t check = 0;
	
	switch(ch)
	{
		case 1:   check = Latch_In_Read(1);	 break;
		case 2:   check = Latch_In_Read(2);	 break;
		case 3:   check = Latch_In_Read(3);	 break;
		case 4:   check = Latch_In_Read(4);	 break;
		case 5:   check = Latch_In_Read(5);	 break;
		case 6:   check = Latch_In_Read(6);	 break;
		case 7:   check = Latch_In_Read(7);	 break;
		case 8:   check = Latch_In_Read(8);	 break;
		case 9:   check = Latch_In_Read(9);	 break;
		case 10:  check = Latch_In_Read(10); break;
		case 11:  check = Latch_In_Read(11); break;
		case 12:  check = Latch_In_Read(12); break;
		case 13:  check = Latch_In_Read(13); break;
		case 14:  check = Latch_In_Read(14); break;
		case 15:  check = Latch_In_Read(15); break;
		case 16:  check = Latch_In_Read(16); break;
		case 17:  check = Latch_In_Read(17); break;
		case 18:  check = Latch_In_Read(18); break;
		case 19:  check = Latch_In_Read(19); break;
		case 20:  check = Latch_In_Read(20); break;
		case 21:  check = Latch_In_Read(21); break;
		case 22:  check = Latch_In_Read(22); break;
		case 23:  check = Latch_In_Read(23); break;
		case 24:  check = Latch_In_Read(24); break;
		default:break;
	}
	
	return check;
}


uint8_t Safety_Sensor_Check(void)
{
	Latch_In_Set();
	/*
	if(Input_Check(11) == LOW || Input_Check(12) == LOW)
	{
		return CHECK_SENSING;
	}
	*/
	return CHECK_SAFE_NONE;
}


uint8_t Button_Check(void)
{
	uint8_t check = CHECK_BTN_NONE;
	
	Latch_In_Set();
	
	if(Input_Check(1) == LOW && Input_Check(2) == LOW && Input_Check(3) == HIGH)
	//if(Input_Check(1) == HIGH && Input_Check(2) == HIGH && Input_Check(3) == LOW)
	{
		check = CHECK_BTN_START;
	}
	else if(Input_Check(3) == LOW)
	{
		check = CHECK_BTN_STOP;
	}
	
	return check;
}


uint8_t Product_Detect(void)
{
	uint8_t detect = CHECK_CH_NONE;
	
	Latch_In_Set();
	
	nop();	
	nop();
	if(Input_Check(4) == LOW)
	{
		nop();	
		
		detect |= CHECK_CH_1;
	nop();
	nop();	
	}
	
	if(Input_Check(5) == LOW)
	{
		nop();
		nop();
		detect |= CHECK_CH_2;
	}
	
	if(Input_Check(6) == LOW)
	{
		nop();
		nop();
		detect |= CHECK_CH_3;
	}
	
	if(Input_Check(7) == LOW)
	{
		detect |= CHECK_CH_4;
	}
	
	return detect;
}


void Result_Led_Display_Clear(uint8_t onoff)
{
	Switch_Set(onoff, 1);
	Switch_Set(onoff, 2);
	Switch_Set(onoff, 3);
	Switch_Set(onoff, 4);
	Switch_Set(onoff, 5);
	Switch_Set(onoff, 6);
	Switch_Set(onoff, 7);
	Switch_Set(onoff, 8);
}


void Result_Led_Off(uint8_t ch)
{
	Switch_Set(OFF, ch);
	Switch_Set(OFF, ch+4);
}


void Result_Led_Idle_Run(void)
{
	static uint8_t cnt = 0;
	
	switch(cnt++)
	{
		case 18:
		{
			Switch_Set(ON, 1);
			Switch_Set(ON, 2);
			Switch_Set(ON, 3);
			Switch_Set(ON, 4);
			Switch_Set(ON, 5);
			Switch_Set(ON, 6);
			Switch_Set(ON, 7);
			Switch_Set(ON, 8);
		}break;
		case 19:
		{
			Switch_Set(OFF, 1);
			Switch_Set(OFF, 2);
			Switch_Set(OFF, 3);
			Switch_Set(OFF, 4);
			Switch_Set(OFF, 5);
			Switch_Set(OFF, 6);
			Switch_Set(OFF, 7);
			Switch_Set(OFF, 8);
			cnt = 0;
		}break;
		default:break;
	}
}


void Result_Led_Test_Run(void)
{
	static uint8_t blink = OFF;
	static uint8_t ccc = ON;
	
	if(ccc == ON)
	{
		ccc = OFF;
		if(detect_device & CHECK_CH_1)	
		{
			Switch_Set(blink, 1);
			Switch_Set(blink^1, 5);
		}
	
		if(detect_device & CHECK_CH_2)
		{
			Switch_Set(blink, 2);
			Switch_Set(blink^1, 6);
		}

		if(detect_device & CHECK_CH_3)
		{
			Switch_Set(blink, 3);
			Switch_Set(blink^1, 7);
		}
	
		if(detect_device & CHECK_CH_4)
		{
			Switch_Set(blink, 4);
			Switch_Set(blink^1, 8);
		}
		blink ^= 1;
	}
	else ccc = ON;
}


void Result_Led_Error(void)
{
	static uint8_t cnt = 0;
	
	Switch_Set(OFF, 1);
	Switch_Set(OFF, 2);
	Switch_Set(OFF, 3);
	Switch_Set(OFF, 4);
	
	switch(cnt++)
	{
		case 0:
		case 2:
		{
			Switch_Set(ON, 5);
			Switch_Set(ON, 6);
			Switch_Set(ON, 7);
			Switch_Set(ON, 8);
		}break;
		case 1:
		case 3:
		{
			Switch_Set(OFF, 5);
			Switch_Set(OFF, 6);
			Switch_Set(OFF, 7);
			Switch_Set(OFF, 8);
		}break;
		case 4:
		{
			cnt = 0;
		}break;
		default:break;
	}
}


void Result_Led_Display(uint8_t ch1, uint8_t ch2, uint8_t ch3, uint8_t ch4)
{
	if(detect_device & CHECK_CH_1)
	{
		Switch_Set(ch1, 1);
		Switch_Set(ch1^1, 5);
	}
	else
	{
		Switch_Set(OFF, 1);
		Switch_Set(OFF, 5);
	}
	
	if(detect_device & CHECK_CH_2)
	{
		Switch_Set(ch2, 2);
		Switch_Set(ch2^1, 6);
	}
	else
	{
		Switch_Set(OFF, 2);
		Switch_Set(OFF, 6);
	}
	
	if(detect_device & CHECK_CH_3)
	{
		Switch_Set(ch3, 3);
		Switch_Set(ch3^1, 7);
	}
	else
	{
		Switch_Set(OFF, 3);
		Switch_Set(OFF, 7);
	}
	
	if(detect_device & CHECK_CH_4)
	{
		Switch_Set(ch4, 4);
		Switch_Set(ch4^1, 8);
	}
	else
	{
		Switch_Set(OFF, 4);
		Switch_Set(OFF, 8);
	}
}


void Jig_Cylinder_Set(uint8_t onoff)
{
	switch(onoff)
	{
		case ON:	Switch_Set(OFF, 9); Switch_Set(ON, 10); break;
		case OFF:	Switch_Set(ON, 9); Switch_Set(OFF, 10); break;
		default:break;
	}
}


void Press_Cylinder_Set(uint8_t onoff)
{
	switch(onoff)
	{
		//case ON:	Switch_Set(OFF, 12); Switch_Set(ON, 12); break;
		//case OFF:	Switch_Set(ON, 12); Switch_Set(OFF, 12); break;
		case ON:	Switch_Set(ON, 11);  break;
		case OFF:	Switch_Set(OFF, 11);  break;
		default:break;
	}
}


void USB_Cylinder_Set(uint8_t onoff)
{
	switch(onoff)
	{
		case ON:	Switch_Set(ON, 12); Switch_Set(ON, 13); break;
		case OFF:	Switch_Set(OFF, 12); Switch_Set(OFF, 13); break;
		default:break;
	}
}


void Pin_Cylinder_Set(uint8_t onoff)
{
	switch(onoff)
	{
		//case ON:	Switch_Set(ON, 12); Switch_Set(ON, 16); break;
		//case OFF:	Switch_Set(OFF, 12); Switch_Set(OFF, 16); break;
		//case ON:	Switch_Set(ON, 12); break;
		//case OFF:	Switch_Set(OFF, 12); break;
		default:break;
	}
}


void Jig_Cylinder_Control(uint8_t onoff)
{
	if(m_McuInfo.Tester.status == TESTER_STATUS_ERROR) return;
	
	Mcu_Timer_Int_Enable(TIMER2);
	switch(onoff)
	{
		case ON:
		{
			for(Timer2_count = 0; Timer2_count < JIG_CTL_TIMEOUT;)
			{
				Jig_Cylinder_Set(ON);
				if(Jig_Position_Check() == CHECK_POS_TEST) break;
			}
		}break;
		case OFF:
		{
			for(Timer2_count = 0; Timer2_count < JIG_CTL_TIMEOUT;)
			{
				Jig_Cylinder_Set(OFF);
				if(Jig_Position_Check() == CHECK_POS_READY) break;
			}
		}break;
		default:break;
	}
	Mcu_Timer_Int_Disable(TIMER2);
	
	if(Timer2_count >= JIG_CTL_TIMEOUT) m_McuInfo.Tester.status = TESTER_STATUS_ERROR;
	else _delay_ms(500);
}


void Press_Cylinder_Control(uint8_t onoff)
{
	if(m_McuInfo.Tester.status == TESTER_STATUS_ERROR) return;
	
	Mcu_Timer_Int_Enable(TIMER2);
	switch(onoff)
	{
		case ON:
		{
			for(Timer2_count = 0; Timer2_count < PRESS_CTL_TIMEOUT;)
			{
				Press_Cylinder_Set(ON);
				if(Press_Position_Check() == CHECK_POS_TEST) break;
			}
		}break;
		case OFF:
		{
			for(Timer2_count = 0; Timer2_count < PRESS_CTL_TIMEOUT;)
			{
				Press_Cylinder_Set(OFF);
				if(Press_Position_Check() == CHECK_POS_READY) break;
			}
		}break;
		default:break;
	}
	Mcu_Timer_Int_Disable(TIMER2);
	
	if(Timer2_count >= PRESS_CTL_TIMEOUT) m_McuInfo.Tester.status = TESTER_STATUS_ERROR;
	else _delay_ms(500);
}


void USB_Cylinder_Control(uint8_t onoff)
{
	if(m_McuInfo.Tester.status == TESTER_STATUS_ERROR) return;
	
	Mcu_Timer_Int_Enable(TIMER2);
	switch(onoff)
	{
		case ON:
		{
			for(Timer2_count = 0; Timer2_count < USB_CTL_TIMEOUT;)
			{
				USB_Cylinder_Set(ON);
				if(USB_Position_Check() == CHECK_POS_TEST) break;
			}
		}break;
		case OFF:
		{
			for(Timer2_count = 0; Timer2_count < USB_CTL_TIMEOUT;)
			{
				USB_Cylinder_Set(OFF);
				if(USB_Position_Check() == CHECK_POS_READY) break;
			}
		}break;
		default:break;
	}
	Mcu_Timer_Int_Disable(TIMER2);
	
	if(Timer2_count >= USB_CTL_TIMEOUT) m_McuInfo.Tester.status = TESTER_STATUS_ERROR;
	else _delay_ms(500);
}


void Pin_Cylinder_Control(uint8_t onoff)
{
	if(m_McuInfo.Tester.status == TESTER_STATUS_ERROR) return;
	
	Mcu_Timer_Int_Enable(TIMER2);
	switch(onoff)
	{
		case ON:
		{
			for(Timer2_count = 0; Timer2_count < PIN_CTL_TIMEOUT;)
			{
				Pin_Cylinder_Set(ON);
				if(Pin_Position_Check() == CHECK_POS_TEST) break;
				
			}
		}break;
		case OFF:
		{
			for(Timer2_count = 0; Timer2_count < PIN_CTL_TIMEOUT;)
			{
				Pin_Cylinder_Set(OFF);
				if(Pin_Position_Check() == CHECK_POS_READY) break;
				
			}
		}break;
		default:break;
	}
	Mcu_Timer_Int_Disable(TIMER2);
	//if(Timer2_count >= PIN_CTL_TIMEOUT) m_McuInfo.Tester.status = TESTER_STATUS_ERROR;
	//else _delay_ms(500);
}


uint8_t Jig_Position_Check(void)
{
	Latch_In_Set();
	
	if(Input_Check(8) == HIGH && Input_Check(9) == HIGH)	return CHECK_POS_NONE;
	else if(Input_Check(8) == LOW)							return CHECK_POS_READY;
	else if(Input_Check(9) == LOW)							return CHECK_POS_TEST;
	
	return CHECK_POS_NONE;
}

uint8_t Press_Position_Check(void)
{
	Latch_In_Set();
	
	if(Input_Check(10) == HIGH && Input_Check(11) == HIGH)	return CHECK_POS_NONE;
	else if(Input_Check(10) == LOW)							return CHECK_POS_READY;
	else if(Input_Check(11) == LOW)							return CHECK_POS_TEST;
	
	return CHECK_POS_NONE;
	
}

uint8_t USB_Position_Check(void)
{
	Latch_In_Set();
	
	if(Input_Check(12) == HIGH && Input_Check(13) == HIGH &&
	   Input_Check(14) == HIGH && Input_Check(15) == HIGH)		return CHECK_POS_NONE;
	else if(Input_Check(12) == LOW && Input_Check(14) == LOW)	return CHECK_POS_READY;
	else if(Input_Check(13) == LOW && Input_Check(15) == LOW)	return CHECK_POS_TEST;
	
	//return CHECK_POS_NONE;
}


uint8_t Pin_Position_Check(void)
{
	Latch_In_Set();
	
	//if(Input_Check(16) == HIGH && Input_Check(17) == HIGH &&
	   //Input_Check(18) == HIGH && Input_Check(19) == HIGH)		return CHECK_POS_NONE;
	//else if(Input_Check(16) == LOW && Input_Check(18) == LOW)	return CHECK_POS_READY;
	//else if(Input_Check(17) == LOW && Input_Check(19) == LOW)	return CHECK_POS_TEST;
	//if(Input_Check(16) == HIGH && Input_Check(17) == HIGH &&
	   //Input_Check(18) == HIGH && Input_Check(19) == HIGH)		return CHECK_POS_READY;
	//else if(Input_Check(16) == LOW) return CHECK_POS_READY;
	//else if(Input_Check(17) == LOW) return CHECK_POS_TEST;
	//nop();
	//nop();
	//return CHECK_POS_NONE;
		
	//if(Input_Check(16) == HIGH && Input_Check(17) == HIGH &&
	//Input_Check(18) == HIGH && Input_Check(19) == HIGH)		return CHECK_POS_NONE;
	//else if(Input_Check(16) == LOW && Input_Check(18) == LOW)	return CHECK_POS_READY;
	//else if(Input_Check(17) == LOW && Input_Check(19) == LOW)	return CHECK_POS_TEST;
	//if(Input_Check(16) == HIGH && Input_Check(17) == HIGH &&
	//Input_Check(18) == HIGH && Input_Check(19) == HIGH)		return CHECK_POS_READY;
	//if(Input_Check(16) == LOW) return CHECK_POS_READY;
	//else if(Input_Check(16) == LOW) return CHECK_POS_TEST;
	//else if(Input_Check(17) == LOW) return CHECK_POS_TEST;
	//nop();
	//nop();
	//return CHECK_POS_NONE;
	//return CHECK_POS_READY;
	
	
}


void Cylinder_Set(uint8_t onoff)
{
	switch(onoff)
	{
		case ON:
		{
			Jig_Cylinder_Control(ON);
			Press_Cylinder_Control(ON);
//			Pin_Cylinder_Control(ON);
			USB_Cylinder_Control(ON);
		}break;
		case OFF:
		{
			USB_Cylinder_Control(OFF);
//			Pin_Cylinder_Control(OFF);
			Press_Cylinder_Control(OFF);
			Jig_Cylinder_Control(OFF);
		}break;
		default:break;
	}
}


ISR(TIMER2_COMPA_vect)
{
	if(Timer2_count++ >= 10000) Mcu_Timer_Int_Disable(TIMER2);
}