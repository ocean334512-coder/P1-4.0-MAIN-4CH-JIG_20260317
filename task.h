#ifndef TEST_H_
#define TEST_H_

#include "config.h"


// Protocol Command define
#define  CMD_TESTER_INFO		0x00
#define  TESTER_FW_VERSON		0x00

#define  CMD_TESTER_SIGNAL		0x01
#define  TESTER_INIT			0x00
#define  PC_TESTER_START		0x01
#define  PC_TESTER_STOP			0x02
#define  TESTER_PC_START		0x11
#define  TESTER_PC_STOP			0x12
#define  OK_BUTTON				0xF1
#define  NG_BUTTON				0xF2
#define  QR_READ				0xA1

#define  CMD_CONTROL_LIST		0x11
#define  PRODUCT_DETECT			0x01
#define  RESULT_DISPLAY			0x02
#define  RELAY_CONTROL			0x03
#define  VCC_ONOFF				0x04
#define  DPDM_ONOFF				0x05

void Cmd_Run(uint8_t cmd, uint8_t item, uint8_t *data);

#define BTN_STAND_BY			0
#define BTN_START				1
#define BTN_STOP				2
#define BTN_RESET				3

uint8_t Button_Run(uint8_t status);

void Cmd_Tester_Information(uint8_t item, uint8_t *data);
void Cmd_Tester_Signal(uint8_t item, uint8_t *data);
void Cmd_Control_List(uint8_t item, uint8_t *data);

void Send_To_Pc_Protocol(uint8_t cmd, uint8_t item, uint16_t len, uint8_t *data);
uint8_t Crc_Check(uint8_t *buf, uint16_t len);


#endif /* TEST_H_ */