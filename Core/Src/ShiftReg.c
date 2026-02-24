#include "stm32f051x8.h"
#include "stm32f0xx_hal.h"
#include "stm32f0xx_hal_spi.h"
#include "ShiftReg.h"
#include "main.h"


void ShiftReg_Init(void) {

    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef GPIOA_InitStruct_RCLK = {};
    GPIOA_InitStruct_RCLK.Pin = GPIO_PIN_5; // RCLK pin
    GPIOA_InitStruct_RCLK.Mode = GPIO_MODE_OUTPUT_PP;
    GPIOA_InitStruct_RCLK.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIOA_InitStruct_RCLK);

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET); // Set RCLK low
}

void ShiftReg_Write(uint8_t data) {
    extern SPI_HandleTypeDef hspi1; // Assuming hspi1 is defined and initialized elsewhere

    HAL_SPI_Transmit(&hspi1, &data, 1, HAL_MAX_DELAY); // Transmit data via SPI
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET); // Set RCLK high
    HAL_Delay(1); // Delay to allow data to be latched
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET); // Set RCLK low to latch data
}