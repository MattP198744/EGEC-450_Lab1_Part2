#ifndef SHIFTREG_H
#define SHIFTREG_H

#include "stm32f0xx_hal.h"

/* Initialize the shift register (74HC595) */
void ShiftReg_Init(void);

/* Write a byte to the shift register */
void ShiftReg_Write(uint8_t data);

#endif // SHIFTREG_H