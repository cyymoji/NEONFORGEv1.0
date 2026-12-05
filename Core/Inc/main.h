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
#include "stm32f4xx_hal.h"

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
#define SMALL_DIR_Pin GPIO_PIN_3
#define SMALL_DIR_GPIO_Port GPIOC
#define ENC_SMALL_A_Pin GPIO_PIN_0
#define ENC_SMALL_A_GPIO_Port GPIOA
#define ENC_SMALL_B_Pin GPIO_PIN_1
#define ENC_SMALL_B_GPIO_Port GPIOA
#define ADC_Pin GPIO_PIN_4
#define ADC_GPIO_Port GPIOA
#define SMALL_PWM_Pin GPIO_PIN_7
#define SMALL_PWM_GPIO_Port GPIOA
#define ENC_LF_A_Pin GPIO_PIN_7
#define ENC_LF_A_GPIO_Port GPIOE
#define ENC_LF_A_EXTI_IRQn EXTI9_5_IRQn
#define ENC_LF_B_Pin GPIO_PIN_9
#define ENC_LF_B_GPIO_Port GPIOE
#define LF_PWM_Pin GPIO_PIN_11
#define LF_PWM_GPIO_Port GPIOE
#define LF_DIR_Pin GPIO_PIN_13
#define LF_DIR_GPIO_Port GPIOE
#define WIFI_TX_Pin GPIO_PIN_10
#define WIFI_TX_GPIO_Port GPIOB
#define WIFI_RX_Pin GPIO_PIN_11
#define WIFI_RX_GPIO_Port GPIOB
#define LB_PWM_Pin GPIO_PIN_15
#define LB_PWM_GPIO_Port GPIOB
#define LB_DIR_Pin GPIO_PIN_11
#define LB_DIR_GPIO_Port GPIOD
#define ENC_LB_A_Pin GPIO_PIN_12
#define ENC_LB_A_GPIO_Port GPIOD
#define ENC_LB_B_Pin GPIO_PIN_13
#define ENC_LB_B_GPIO_Port GPIOD
#define ENC_RB_A_Pin GPIO_PIN_6
#define ENC_RB_A_GPIO_Port GPIOC
#define ENC_RB_B_Pin GPIO_PIN_7
#define ENC_RB_B_GPIO_Port GPIOC
#define RB_DIR_Pin GPIO_PIN_8
#define RB_DIR_GPIO_Port GPIOC
#define RB_PWM_Pin GPIO_PIN_10
#define RB_PWM_GPIO_Port GPIOA
#define RF_PWM_Pin GPIO_PIN_11
#define RF_PWM_GPIO_Port GPIOA
#define ENC_RF_A_Pin GPIO_PIN_10
#define ENC_RF_A_GPIO_Port GPIOC
#define ENC_RF_A_EXTI_IRQn EXTI15_10_IRQn
#define ENC_RF_B_Pin GPIO_PIN_12
#define ENC_RF_B_GPIO_Port GPIOC
#define RF_DIR_Pin GPIO_PIN_0
#define RF_DIR_GPIO_Port GPIOD
#define BIG_DIR_Pin GPIO_PIN_3
#define BIG_DIR_GPIO_Port GPIOB
#define ENC_BIG_A_Pin GPIO_PIN_5
#define ENC_BIG_A_GPIO_Port GPIOB
#define ENC_BIG_A_EXTI_IRQn EXTI9_5_IRQn
#define ENC_BIG_B_Pin GPIO_PIN_7
#define ENC_BIG_B_GPIO_Port GPIOB
#define BIG_PWM_Pin GPIO_PIN_9
#define BIG_PWM_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
