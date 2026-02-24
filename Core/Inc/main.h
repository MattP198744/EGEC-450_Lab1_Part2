/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define North_Pin GPIO_PIN_0
#define North_GPIO_Port GPIOA
#define East_Pin GPIO_PIN_1
#define East_GPIO_Port GPIOA
#define Crosswalk_Pin GPIO_PIN_2
#define Crosswalk_GPIO_Port GPIOA
#define NorthB0_Pin GPIO_PIN_0
#define NorthB0_GPIO_Port GPIOB
#define NorthB1_Pin GPIO_PIN_1
#define NorthB1_GPIO_Port GPIOB
#define NorthB2_Pin GPIO_PIN_2
#define NorthB2_GPIO_Port GPIOB
#define EastB3_Pin GPIO_PIN_3
#define EastB3_GPIO_Port GPIOB
#define EastB4_Pin GPIO_PIN_4
#define EastB4_GPIO_Port GPIOB
#define EastB5_Pin GPIO_PIN_5
#define EastB5_GPIO_Port GPIOB
#define CrosswalkB6_Pin GPIO_PIN_6
#define CrosswalkB6_GPIO_Port GPIOB
#define CrosswalkB7_Pin GPIO_PIN_7
#define CrosswalkB7_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
