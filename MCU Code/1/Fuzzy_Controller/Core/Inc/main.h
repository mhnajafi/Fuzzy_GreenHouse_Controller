/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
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
typedef struct
{
	uint16_t			Co2;
	float					Temp;
	float					Humidity;
	
}Inputs_Struct;


typedef struct
{
	uint8_t						Damper;
	uint8_t						Heater;
	GPIO_PinState			Valve;
	GPIO_PinState			Spray;
	GPIO_PinState			Drier;
}Outputs_Struct;


typedef struct
{
	uint8_t 	data[34];
	uint8_t 	Frame[34];
	uint8_t 	Frame_size;
	uint8_t		index;
	uint8_t 	byte[2];
}Buffer_Struct;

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
#define OUT_Damper_Pin GPIO_PIN_1
#define OUT_Damper_GPIO_Port GPIOA
#define OUT_Heater_Pin GPIO_PIN_2
#define OUT_Heater_GPIO_Port GPIOA
#define OUT_Valve_Pin GPIO_PIN_3
#define OUT_Valve_GPIO_Port GPIOA
#define OUT_Spray_Pin GPIO_PIN_4
#define OUT_Spray_GPIO_Port GPIOA
#define OUT_Drier_Pin GPIO_PIN_5
#define OUT_Drier_GPIO_Port GPIOA
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
