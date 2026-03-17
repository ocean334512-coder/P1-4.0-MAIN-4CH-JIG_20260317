#ifndef FUNCTION_H_
#define FUNCTION_H_

#include "config.h"



void Switch_Initialize(void);
void Switch_Set(uint8_t onoff, uint8_t ch);

uint8_t Input_Check(uint8_t ch);

#define CHECK_SAFE_NONE		0x00
#define CHECK_SAFE_SENSING	0x01
uint8_t Safety_Sensor_Check(void);
#define CHECK_BTN_NONE		0x00
#define CHECK_BTN_START		0x01
#define CHECK_BTN_STOP		0x10
uint8_t Button_Check(void);
#define CHECK_CH_NONE		0x00
#define CHECK_CH_1			0x01
#define CHECK_CH_2			0x02
#define CHECK_CH_3			0x04
#define CHECK_CH_4			0x08
uint8_t Product_Detect(void);
void Result_Led_Display_Clear(uint8_t onoff);
void Result_Led_Off(uint8_t ch);
void Result_Led_Idle_Run(void);
void Result_Led_Test_Run(void);
void Result_Led_Error(void);
void Result_Led_Display(uint8_t ch1, uint8_t ch2, uint8_t ch3, uint8_t ch4);

#define JIG_CTL_TIMEOUT		5000
#define PRESS_CTL_TIMEOUT	5000
#define USB_CTL_TIMEOUT		3000
#define PIN_CTL_TIMEOUT		5000
void Jig_Cylinder_Set(uint8_t onoff);
void Press_Cylinder_Set(uint8_t onoff);
void USB_Cylinder_Set(uint8_t onoff);
void Pin_Cylinder_Set(uint8_t onoff);
void Jig_Cylinder_Control(uint8_t onoff);
void Press_Cylinder_Control(uint8_t onoff);
void USB_Cylinder_Control(uint8_t onoff);
void Pin_Cylinder_Control(uint8_t onoff);

#define CHECK_POS_NONE		0x00
#define CHECK_POS_READY		0x01
#define CHECK_POS_TEST		0x02
uint8_t Jig_Position_Check(void);
uint8_t Press_Position_Check(void);
uint8_t USB_Position_Check(void);
uint8_t Pin_Position_Check(void);

void Cylinder_Set(uint8_t onoff);


#endif /* FUNCTION_H_ */ 