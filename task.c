#include "task.h"
#include "function.h"
#include "misc.h"
#include "uart.h"
#include "timer.h"
#include "buzzer.h"

extern const uint8_t FW_Version[5];

volatile uint8_t detect_device = 0;


void Cmd_Run(uint8_t cmd, uint8_t item, uint8_t *data)
{
	switch(cmd)
	{
		case CMD_TESTER_INFO:
		{
			Cmd_Tester_Information(item, data);
		}break;
		case CMD_TESTER_SIGNAL:
		{
			Cmd_Tester_Signal(item, data);
		}break;
		case CMD_CONTROL_LIST:
		{
			Cmd_Control_List(item, data);
		}break;
		default: break;
	}
}


uint8_t Button_Run(uint8_t status)
{
	uint8_t button = 0;
	static uint8_t stop_cnt = 0;
	
	if(Product_Detect() == CHECK_CH_NONE)
	{
		if(m_McuInfo.Tester.status == TESTER_STATUS_START || m_McuInfo.Tester.status == TESTER_STATUS_STOP)
		{
			;
		}
		else
		{
			return BTN_STAND_BY;
		}
	}
	
	button = Button_Check();
	
	switch(status)
	{
		case BTN_STAND_BY:
		{
			stop_cnt = 0;
			
			if(button == CHECK_BTN_START)		return BTN_START;
			else if(button == CHECK_BTN_STOP)	return BTN_STOP;
		}break;
		case BTN_RESET:
		{
			if(button != CHECK_BTN_NONE)		return BTN_RESET;	
		}break;
		case BTN_START:
		{
			if(button == CHECK_BTN_NONE)
			{
				if(m_McuInfo.Tester.status == TESTER_STATUS_IDLE)
				{
					Send_To_Pc_Protocol(CMD_TESTER_SIGNAL, TESTER_PC_START, 0, NULL);
				}
			}		
			else return BTN_START;
		}break;
		case BTN_STOP:
		{
			if(button == CHECK_BTN_STOP && stop_cnt++ < 15) return BTN_STOP;
			else if(stop_cnt >= 15)
			{
				Buzzer_Error();
				
				m_McuInfo.Tester.status = TESTER_STATUS_STOP;
				Send_To_Pc_Protocol(CMD_TESTER_SIGNAL, TESTER_PC_STOP, 0, NULL);
				
				Result_Led_Display_Clear(ON);
				Cylinder_Set(OFF);
				
				return BTN_RESET;
			}
		}break;
	}

	return BTN_STAND_BY;
}


void Cmd_Tester_Information(uint8_t item, uint8_t *data)
{
	uint8_t cmd = CMD_TESTER_INFO;

	switch(item)
	{
		case TESTER_FW_VERSON:
		{
			Send_To_Pc_Protocol(cmd, item, 5, (uint8_t*)FW_Version);
		}break;
		default:break;
	}0
}


void Cmd_Tester_Signal(uint8_t item, uint8_t *data)
{
	uint8_t cmd = CMD_TESTER_SIGNAL;
	
	switch(item)
	{
		case TESTER_INIT:
		{
			Send_To_Pc_Protocol(cmd, item, 0, NULL);
		}break;6+3
		
		
		
		
		
		
		
		case PC_TESTER_START: // CMD 01, ITEM 01
		{
			m_McuInfo.Tester.status = TESTER_STATUS_START;
			
			Result_Led_Display_Clear(OFF);
			Cylinder_Set(ON);
			
			Send_To_Pc_Protocol(cmd, item, 0, NULL);
		}break;
		case PC_TESTER_STOP: // CMD 01, ITEM 02
		{
			m_McuInfo.Tester.status = TESTER_STATUS_STOP;
			
			Send_To_Pc_Protocol(cmd, item, 0, NULL);
		}break;
		case TESTER_PC_START: // CMD 01, ITEM 11
		{
			//Send_To_Pc_Protocol(cmd, item, 0, NULL);
		}break;
		case TESTER_PC_STOP: // CMD 01, ITEM 12
		{
			//Send_To_Pc_Protocol(cmd, item, 0, NULL);
		}break;
		case OK_BUTTON:
		{
			//Send_To_Pc_Protocol(cmd, item, 0, NULL);
		}break;
		case NG_BUTTON:
		{
			//Send_To_Pc_Protocol(cmd, item, 0, NULL);
		}break;
		default:break;
	}
}


void Cmd_Control_List(uint8_t item, uint8_t *data)
{
	uint8_t cmd = CMD_CONTROL_LIST;
	
	uint8_t tx_buf[10] = {0};
	
	switch(item)
	{
		case PRODUCT_DETECT:
		{
			detect_device = Product_Detect();
			
			tx_buf[0] = (detect_device & CHECK_CH_1) >> 0;
			tx_buf[1] = (detect_device & CHECK_CH_2) >> 1;
			tx_buf[2] = (detect_device & CHECK_CH_3) >> 2;
			tx_buf[3] = (detect_device & CHECK_CH_4) >> 3;
			
			Send_To_Pc_Protocol(cmd, item, 4, &tx_buf[0]);
		}break;
		case RESULT_DISPLAY:
		{
			m_McuInfo.Tester.status = TESTER_STATUS_RESULT;
			_delay_ms(150);
			Result_Led_Display(data[0], data[1], data[2], data[3]);
			Cylinder_Set(OFF);
			
			Send_To_Pc_Protocol(cmd, item, 0, NULL);
		}break;
		case RELAY_CONTROL:
		{
			Send_To_Pc_Protocol(cmd, item, 0, NULL);
		}break;
		case VCC_ONOFF:
		{
			Send_To_Pc_Protocol(cmd, item, 0, NULL);
		}break;
		case DPDM_ONOFF:
		{
			Send_To_Pc_Protocol(cmd, item, 0, NULL);
		}break;
		default:break;
	}
}


void Send_To_Pc_Protocol(uint8_t cmd, uint8_t item, uint16_t len, uint8_t *data)
{
	uint8_t tx_buf[256] = {0};
	
	memset(tx_buf, 0, sizeof(tx_buf));
	
	tx_buf[0] = 'I';
	tx_buf[1] = 'T';
	tx_buf[2] = 'M';
	tx_buf[3] = (uint8_t)((len+2) >> 8);
	tx_buf[4] = (uint8_t)((len+2) & 0xFF);
	tx_buf[5] = cmd;
	tx_buf[6] = item;
	if(len > 2)
	{
		memcpy(&tx_buf[7], data, len);
	}
	tx_buf[len + 7] = Crc_Check(&tx_buf[5], len+2);
	
	Mcu_Uart1_Tx_Str_len(tx_buf, len+8);
}


uint8_t Crc_Check(uint8_t *buf, uint16_t len)
{
	uint16_t loop;
	uint16_t  sum = 0;

	for(loop = 0; loop < len; loop++)
	{
		sum += buf[loop];
		
		sum &= 0xFF;
	}
	
	return (sum ^ CRC_KEY);
}