#ifndef SYSTICK_H_
#define SYSTICK_H_

#include "stm32f0xx_hal.h"

void SysTick_Init(void);
void SysTick_Wait(uint32_t delay);

#endif 