/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "stm32h7xx_hal.h"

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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define IMU3_INT1_Pin GPIO_PIN_2
#define IMU3_INT1_GPIO_Port GPIOF
#define IMU3_INT2_Pin GPIO_PIN_6
#define IMU3_INT2_GPIO_Port GPIOF
#define CS3_Pin GPIO_PIN_10
#define CS3_GPIO_Port GPIOF
#define CS1_Pin GPIO_PIN_4
#define CS1_GPIO_Port GPIOA
#define IMU1_INT2_Pin GPIO_PIN_5
#define IMU1_INT2_GPIO_Port GPIOC
#define IMU1_INT1_Pin GPIO_PIN_0
#define IMU1_INT1_GPIO_Port GPIOB
#define IMU2_INT1_Pin GPIO_PIN_1
#define IMU2_INT1_GPIO_Port GPIOG
#define CS2_Pin GPIO_PIN_15
#define CS2_GPIO_Port GPIOE
#define IMU2_INT2_Pin GPIO_PIN_9
#define IMU2_INT2_GPIO_Port GPIOD
#define CS6_Pin GPIO_PIN_11
#define CS6_GPIO_Port GPIOD
#define CS5_Pin GPIO_PIN_12
#define CS5_GPIO_Port GPIOD
#define CS4_Pin GPIO_PIN_13
#define CS4_GPIO_Port GPIOD
#define Baro1_INT_Pin GPIO_PIN_3
#define Baro1_INT_GPIO_Port GPIOG
#define Baro2_INT_Pin GPIO_PIN_4
#define Baro2_INT_GPIO_Port GPIOG
#define LED1_Pin GPIO_PIN_6
#define LED1_GPIO_Port GPIOC
#define LED2_Pin GPIO_PIN_7
#define LED2_GPIO_Port GPIOC
#define LED3_Pin GPIO_PIN_8
#define LED3_GPIO_Port GPIOC
#define TEST1_Pin GPIO_PIN_1
#define TEST1_GPIO_Port GPIOD
#define TEST2_Pin GPIO_PIN_2
#define TEST2_GPIO_Port GPIOD
#define TEST3_Pin GPIO_PIN_3
#define TEST3_GPIO_Port GPIOD
#define TEST4_Pin GPIO_PIN_4
#define TEST4_GPIO_Port GPIOD
#define HITL_GPIO9_Pin GPIO_PIN_7
#define HITL_GPIO9_GPIO_Port GPIOD
#define HITL_GPIO10_Pin GPIO_PIN_9
#define HITL_GPIO10_GPIO_Port GPIOG

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
