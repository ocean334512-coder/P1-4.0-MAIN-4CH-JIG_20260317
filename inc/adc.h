/*
 * adc.h
 *
 * Created: 2021-10-29 오전 9:53:51
 *  Author: user
 */ 


#ifndef ADC_H_
#define ADC_H_

#include "config.h"



void Mcu_Adc_Initialize(void);
uint16_t Mcu_Adc_Read(uint8_t ch);


#endif /* ADC_H_ */