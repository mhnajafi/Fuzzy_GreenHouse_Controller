/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "sht85.h"
#include "fuzzy.h"
#include "user_defines.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define Heater_Duty		TIM2->CCR3
#define Damper_Duty		TIM2->CCR2

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

TIM_HandleTypeDef htim2;

UART_HandleTypeDef huart1;
DMA_HandleTypeDef hdma_usart1_rx;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */
static etError Update_TempHumidity(void);
static etError Update_Co2(void);
static void Fuzzy_Operate(void);
static void Update_Outputs(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
Inputs_Struct 	inputs;
Outputs_Struct 	outputs;
Buffer_Struct 	Buffer;
uint8_t result=0;

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
	HAL_Delay(1000);
	
	
	//start timer2 and config channels 2 and 3 for pwm generation.
	HAL_TIM_Base_Start(&htim2);
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
	HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
	
	//set duty cycle=0 for channel 2 and 3.
	Damper_Duty=0;
	Heater_Duty=0;
	
	//Initialize SHT85 Sensor
	result = SHT85_SoftReset();
	result=SHT85_StartPeriodicMeasurment(PERI_MEAS_MEDIUM_1_HZ);
	
	//Initialize Co2 Sensor
	HAL_UART_Transmit(&huart1,"M 6\r\n",5,10);// Send Mode for Z and z outputs 
	Buffer.index=0;
	HAL_UART_Receive_IT(&huart1,Buffer.byte,1);
	

	
	
	//Declare all of fuzzy sets
	declaration();
	
  /* USER CODE END 2 */
	
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
		result=		Update_TempHumidity();
		result|=	Update_Co2();
		if(result==NO_ERROR)
		{					
			Fuzzy_Operate();
			Update_Outputs();
		}
		HAL_Delay(500);
		
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.Prediv1Source = RCC_PREDIV1_SOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  RCC_OscInitStruct.PLL2.PLL2State = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure the Systick interrupt time
  */
  __HAL_RCC_PLLI2S_ENABLE();
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 36;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 1000;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_ENABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 9600;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel5_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel5_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, OUT_Valve_Pin|OUT_Spray_Pin|OUT_Drier_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : OUT_Valve_Pin OUT_Spray_Pin OUT_Drier_Pin */
  GPIO_InitStruct.Pin = OUT_Valve_Pin|OUT_Spray_Pin|OUT_Drier_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

/**
  * @brief  This function updates temp and humidty.
  * @retval etError
  */
static etError Update_TempHumidity(void)
{
	etError error=NO_ERROR;
	
	error=SHT85_ReadMeasurementBuffer(&inputs.Temp,&inputs.Humidity);
	if(error != NO_ERROR)
	{
		error = SHT85_SoftReset();
	}

	return error;
}


/**
  * @brief  This function updates Co2.
  * @retval etError
  */
static etError Update_Co2(void)
{	
	int raw=0,filtered=0 ;
	
	if(Buffer.Frame_size > 17)
	{
		//Format is= Z ##### z #####\r\n
		// "Z xxxxx z xxxxx" (CO2 filtered and unfiltered) 
		
		raw  = Buffer.Frame[15]-0x30; 
		raw +=(Buffer.Frame[14]-0x30)*10; 
		raw +=(Buffer.Frame[13]-0x30)*100; 
		raw +=(Buffer.Frame[12]-0x30)*1000; 
		raw +=(Buffer.Frame[11]-0x30)*10000;
			
		filtered  = Buffer.Frame[7]-0x30; 
		filtered +=(Buffer.Frame[6]-0x30)*10; 
		filtered +=(Buffer.Frame[5]-0x30)*100; 
		filtered +=(Buffer.Frame[4]-0x30)*1000; 
		filtered +=(Buffer.Frame[3]-0x30)*10000;
		
		inputs.Co2=filtered/100;
		return NO_ERROR;
	}
	else return TIMEOUT_ERROR;
}


/**
  * @brief  This function Calculates the output values according to the inputs
						and fuzzy rules.
  * @retval None
  */
static void Fuzzy_Operate(void)
{
	double c_value=0,c_value1=0;
	
	//Calculate the Damper position
	grad_derv(Input_CO2, m);
	map_func(Input_CO2, m, inputs.Co2);
	user_ruleset();
	c_value = defuzzify(0, 8, Output_Damper);
	grad_derv(Output_Damper, m);
	map_func(Output_Damper, m, c_value);
	outputs.Damper=	c_value;
	
	//Calculate the Heater PWM and the Valve state
	grad_derv(Input_Temp, m);
	map_func(Input_Temp, m, inputs.Temp);
	user_ruleset();
	c_value = defuzzify(0, 8, Output_Heater);
	grad_derv(Output_Heater, m);
	map_func(Output_Heater, m, c_value);
	c_value1 = defuzzify(0, 8, Output_Valve);
	grad_derv(Output_Valve, m);
	map_func(Output_Valve, m, c_value1);
	outputs.Heater=	c_value;
	if (c_value1 > 60) 			outputs.Valve= GPIO_PIN_SET;
	else if(c_value < 40)		outputs.Valve= GPIO_PIN_RESET;
	
	//Calculate the Spray and the Drier state
	grad_derv(Input_Humidity, m);
	map_func(Input_Humidity, m, inputs.Humidity);
	user_ruleset();
	c_value = defuzzify(0, 8, Output_Spray);
	grad_derv(Output_Spray, m);
	map_func(Output_Spray, m, c_value);
	c_value1 = defuzzify(0, 8, Output_Drier);
	grad_derv(Output_Drier, m);
	map_func(Output_Drier, m, c_value1);
	if (c_value > 60) 			outputs.Spray= GPIO_PIN_SET;
	else if(c_value < 40)		outputs.Spray= GPIO_PIN_RESET;
	if (c_value1 > 60) 			outputs.Drier= GPIO_PIN_SET;
	else if(c_value1 < 40)	outputs.Drier= GPIO_PIN_RESET;

}

/**
  * @brief  This function sets the output values to the prepherals
  * @retval None
  */
static void Update_Outputs(void)
{

	HAL_GPIO_WritePin(OUT_Valve_GPIO_Port, OUT_Valve_Pin, outputs.Valve);
	HAL_GPIO_WritePin(OUT_Spray_GPIO_Port, OUT_Spray_Pin, outputs.Spray);
	HAL_GPIO_WritePin(OUT_Drier_GPIO_Port, OUT_Drier_Pin, outputs.Spray);	
	Damper_Duty=	outputs.Damper*10;
	Heater_Duty=	outputs.Heater*10;
	
}


/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
