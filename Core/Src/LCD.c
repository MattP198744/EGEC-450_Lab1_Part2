#include "LCD.h"
#include "SysTick.h"
#include "stm32f051x8.h"
#include "stm32f0xx_hal.h"

#define LCD_RS_HIGH() HAL_GPIO_WritePin(GPIOF, GPIO_PIN_6, GPIO_PIN_SET)
#define LCD_RS_LOW() HAL_GPIO_WritePin(GPIOF, GPIO_PIN_6, GPIO_PIN_RESET)
#define LCD_EN_HIGH() HAL_GPIO_WritePin(GPIOF, GPIO_PIN_7, GPIO_PIN_SET)
#define LCD_EN_LOW() HAL_GPIO_WritePin(GPIOF, GPIO_PIN_7, GPIO_PIN_RESET)
#define LCD_RW_LOW() HAL_GPIO_WritePin(GPIOF, GPIO_PIN_1, GPIO_PIN_RESET) // RW = 0 (Write mode)

void SendPulse(void) {
    LCD_EN_HIGH();
    SysTick_Wait(6); // Wait for 6us
    LCD_EN_LOW();
    SysTick_Wait(6); // Wait for 6us
}

void LCD_Write4Bits(uint8_t data) {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, (data & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET); // D4
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, (data & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET); // D5
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, (data & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET); // D6
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, (data & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET); // D7
    SendPulse();
}

void SendCmd(void) {
    LCD_EN_LOW();
    LCD_RS_LOW();
    SendPulse();
    SysTick_Wait(40); // Wait for command to process
}

void LCD_OutCmd(unsigned char command) {
    LCD_RS_LOW();
    LCD_RW_LOW();
    LCD_Write4Bits(command);
    unsigned char cmd_low = (0x0F & command); // Lower nibble
    unsigned char cmd_high = (0xF0 & command) >> 4; // Higher nibble

    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, (cmd_high & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET); // D4
    SendCmd();
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, (cmd_low & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET); // D4
    SendCmd();
    SysTick_Wait(160); // Wait for command to process
}

void SendChar() {
    LCD_EN_LOW();
    LCD_RS_HIGH();
    SendPulse();
    SysTick_Wait(1600); // Wait for char to process
}

void LCD_OutChar(char letter) {
    LCD_RS_HIGH();
    LCD_RW_LOW();
    LCD_Write4Bits(letter);
    LCD_Write4Bits(letter & 0x0F);
    SysTick_Wait(1600); // Wait for char to process
}

void LCD_OutString(char *str) {
    while(*str) {
        LCD_OutChar(*str++);
    }
}

void LCD_Clear(void) {
    LCD_OutCmd(0x01); // Clear display command
    SysTick_Wait(2000); // Wait for clear command to process
}


void LCD_Init(void) {
    
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOF_CLK_ENABLE();

    GPIO_InitTypeDef GPIOC_InitStruct_Data = {};
    GPIOC_InitStruct_Data.Pin = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
    GPIOC_InitStruct_Data.Mode = GPIO_MODE_OUTPUT_PP;
    GPIOC_InitStruct_Data.Pull = GPIO_NOPULL;
    GPIOC_InitStruct_Data.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &GPIOC_InitStruct_Data);

    GPIO_InitTypeDef GPIOF_InitStruct_RS = {};
    GPIOF_InitStruct_RS.Pin = GPIO_PIN_6;
    GPIOF_InitStruct_RS.Mode = GPIO_MODE_OUTPUT_PP;
    GPIOF_InitStruct_RS.Pull = GPIO_NOPULL;
    GPIOF_InitStruct_RS.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOF, &GPIOF_InitStruct_RS);

    GPIO_InitTypeDef GPIOF_InitStruct_En = {};
    GPIOF_InitStruct_En.Pin = GPIO_PIN_7;
    GPIOF_InitStruct_En.Mode = GPIO_MODE_OUTPUT_PP;
    GPIOF_InitStruct_En.Pull = GPIO_NOPULL;
    GPIOF_InitStruct_En.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOF, &GPIOF_InitStruct_En);

    LCD_EN_LOW();
    LCD_RS_LOW();
    HAL_GPIO_WritePin(GPIOF, GPIO_PIN_1, GPIO_PIN_RESET); // RW = 0 (Write mode)

    LCD_OutCmd(0x33); // Initialize LCD to 4-bit mode
    SysTick_Wait(5000); // Wait for more than 4.1ms
    LCD_OutCmd(0x33); // Initialize LCD to 4-bit mode
    SysTick_Wait(160); // Wait for more than 100us
    LCD_OutCmd(0x33); // Initialize LCD to 4-bit mode
    SysTick_Wait(160); // Wait for more than 100us

    LCD_OutCmd(0x32); // Set to 4-bit mode
    LCD_Clear();
    LCD_OutCmd(0x10);
    LCD_OutCmd(0x06); // Entry mode set
}