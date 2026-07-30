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
#include "stm32l0xx_hal.h"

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
#define IRD_TPS_FLT_Pin GPIO_PIN_0
#define IRD_TPS_FLT_GPIO_Port GPIOA
#define SDR_TPS_FLT_Pin GPIO_PIN_1
#define SDR_TPS_FLT_GPIO_Port GPIOA
#define USER_LED1_Pin GPIO_PIN_0
#define USER_LED1_GPIO_Port GPIOB
#define USER_LED2_Pin GPIO_PIN_1
#define USER_LED2_GPIO_Port GPIOB
#define USER_LED3_Pin GPIO_PIN_2
#define USER_LED3_GPIO_Port GPIOB
#define SWITCH3_LED_NEG_Pin GPIO_PIN_10
#define SWITCH3_LED_NEG_GPIO_Port GPIOB
#define TEST_5V_SWITCH_Pin GPIO_PIN_11
#define TEST_5V_SWITCH_GPIO_Port GPIOB
#define IRD_ENABLE_Pin GPIO_PIN_13
#define IRD_ENABLE_GPIO_Port GPIOB
#define LNA_ENABLE_Pin GPIO_PIN_14
#define LNA_ENABLE_GPIO_Port GPIOB
#define SDR_ENABLE_Pin GPIO_PIN_15
#define SDR_ENABLE_GPIO_Port GPIOB
#define SWITCH2_NO_Pin GPIO_PIN_8
#define SWITCH2_NO_GPIO_Port GPIOC
#define SWITCH2_LED_POS_Pin GPIO_PIN_9
#define SWITCH2_LED_POS_GPIO_Port GPIOC
#define SWITCH1_NO_Pin GPIO_PIN_8
#define SWITCH1_NO_GPIO_Port GPIOA
#define SWITCH1_LED_POS_Pin GPIO_PIN_9
#define SWITCH1_LED_POS_GPIO_Port GPIOA
#define SWITCH1_LED_NEG_Pin GPIO_PIN_10
#define SWITCH1_LED_NEG_GPIO_Port GPIOA
#define SWITCH2_LED_NEG_Pin GPIO_PIN_10
#define SWITCH2_LED_NEG_GPIO_Port GPIOC
#define SWITCH3_NO_Pin GPIO_PIN_8
#define SWITCH3_NO_GPIO_Port GPIOB
#define SWITCH3_LED_POS_Pin GPIO_PIN_9
#define SWITCH3_LED_POS_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
