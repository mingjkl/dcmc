/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"      /*标准输入输出定义*/
#include "string.h"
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
#define MON_VIN48_Pin GPIO_PIN_3
#define MON_VIN48_GPIO_Port GPIOA
#define MOTOR_CUR_THU_Pin GPIO_PIN_4
#define MOTOR_CUR_THU_GPIO_Port GPIOA
#define M1_CUR_Pin GPIO_PIN_0
#define M1_CUR_GPIO_Port GPIOB
#define M2_CUR_Pin GPIO_PIN_1
#define M2_CUR_GPIO_Port GPIOB
#define KEY1_Pin GPIO_PIN_10
#define KEY1_GPIO_Port GPIOB
#define KEY2_Pin GPIO_PIN_11
#define KEY2_GPIO_Port GPIOB
#define KEY3_Pin GPIO_PIN_12
#define KEY3_GPIO_Port GPIOB
#define KEY4_Pin GPIO_PIN_13
#define KEY4_GPIO_Port GPIOB
#define CONTACT1_Pin GPIO_PIN_14
#define CONTACT1_GPIO_Port GPIOB
#define CONTACT2_Pin GPIO_PIN_15
#define CONTACT2_GPIO_Port GPIOB
#define CONTACT3_Pin GPIO_PIN_8
#define CONTACT3_GPIO_Port GPIOA
#define EM2_ENABLE_Pin GPIO_PIN_11
#define EM2_ENABLE_GPIO_Port GPIOA
#define EM1_ENABLE_Pin GPIO_PIN_12
#define EM1_ENABLE_GPIO_Port GPIOA
#define M1_IN1_Pin GPIO_PIN_3
#define M1_IN1_GPIO_Port GPIOB
#define M1_IN2_Pin GPIO_PIN_4
#define M1_IN2_GPIO_Port GPIOB
#define M2_IN1_Pin GPIO_PIN_5
#define M2_IN1_GPIO_Port GPIOB
#define M2_IN2_Pin GPIO_PIN_6
#define M2_IN2_GPIO_Port GPIOB
#define FAULT_Pin GPIO_PIN_7
#define FAULT_GPIO_Port GPIOB
#define FLASH_LED_Pin GPIO_PIN_8
#define FLASH_LED_GPIO_Port GPIOB
#define FCN_LED1_Pin GPIO_PIN_9
#define FCN_LED1_GPIO_Port GPIOB

#define DOOR_STATUS_LED_Pin GPIO_PIN_2
#define DOOR_STATUS_LED_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */

#define CURRENT_K1_Port GPIOA
#define CURRENT_K2_Port GPIOA
#define CURRENT_K3_Port GPIOA
#define CURRENT_K4_Port GPIOB

#define CURRENT_K1_Pin GPIO_PIN_0
#define CURRENT_K2_Pin GPIO_PIN_5
#define CURRENT_K3_Pin GPIO_PIN_1
#define CURRENT_K4_Pin GPIO_PIN_2

#define RX_BUFFER_SIZE 255

#define bool	uint8_t
#define true	1
#define false	0

enum work_mode_e
{
  WORK_MODE_NORMAL = 0,
  WORK_MODE_DEBUG,
  WORK_MODE_FACTORY,
  WORK_MODE_DEBUG_KEY,
  WORK_MODE_DEBUG_UART,
};

extern ADC_HandleTypeDef hadc1;
extern ADC_HandleTypeDef hadc2;


void uart_sent(uint8_t *pData);

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

