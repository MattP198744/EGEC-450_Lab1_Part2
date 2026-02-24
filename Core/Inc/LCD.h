#ifndef LCD_H_
#define LCD_H_

#include "stm32f0xx_hal.h"
#include "SysTick.h"

/* Initialize the LCD */
void LCD_Init(void);
/* Send a pulse to the LCD */
void SendPulse(void);
/* Send a command to the LCD */
void SendCmd(void);
/* Send a command to the LCD */
void LCD_OutCmd(uint8_t command);
/* Send a character to the LCD */
void LCD_OutChar(char letter);
/* Send a string to the LCD */
void LCD_OutString(char *str);
/* Clear the LCD display */
void LCD_Clear(void);
/* Write 4 bits of data to the LCD */
void LCD_Write4Bits(uint8_t data);
/* Set the cursor position on the LCD */
void LCD_SetCursor(uint8_t col, uint8_t row);
/* Print string to the LCD  */
void LCD_PrintString(char *str);

#endif