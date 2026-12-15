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
#include "stm32f1xx_hal.h"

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
#define ps2_CS_Pin GPIO_PIN_4
#define ps2_CS_GPIO_Port GPIOA
#define ps2_CLK_Pin GPIO_PIN_5
#define ps2_CLK_GPIO_Port GPIOA
#define ps2_DAT_Pin GPIO_PIN_6
#define ps2_DAT_GPIO_Port GPIOA
#define ps2_CMD_Pin GPIO_PIN_7
#define ps2_CMD_GPIO_Port GPIOA
#define L_IN2_Pin GPIO_PIN_10
#define L_IN2_GPIO_Port GPIOB
#define R_IN2_Pin GPIO_PIN_11
#define R_IN2_GPIO_Port GPIOB
#define OLED_SCL_Pin GPIO_PIN_12
#define OLED_SCL_GPIO_Port GPIOB
#define OLED_SDA_Pin GPIO_PIN_13
#define OLED_SDA_GPIO_Port GPIOB
#define ENC_RA_Pin GPIO_PIN_14
#define ENC_RA_GPIO_Port GPIOB
#define ENC_RA_EXTI_IRQn EXTI15_10_IRQn
#define ENC_RB_Pin GPIO_PIN_15
#define ENC_RB_GPIO_Port GPIOB
#define ENC_LA_Pin GPIO_PIN_8
#define ENC_LA_GPIO_Port GPIOB
#define ENC_LA_EXTI_IRQn EXTI9_5_IRQn
#define ENC_LB_Pin GPIO_PIN_9
#define ENC_LB_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
