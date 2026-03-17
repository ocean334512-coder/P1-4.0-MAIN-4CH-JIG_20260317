#ifndef GPIO_H_
#define GPIO_H_

#include "config.h"





void Mcu_Gpio_Initialize(void);
void Mcu_Gpio_Int_Enable(uint8_t select);
void Mcu_Gpio_Int_Disable(uint8_t select);
void Mcu_Gpio_Int_Flag_Clear(uint8_t select);


#endif /* GPIO_H_ */