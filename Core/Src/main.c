/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */


#include "action.h"
#include "ctrl_logic.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */


/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */



#define DEVICE_NAME_SYMBOL "DEVICE_NAME:DCMC\r\n"
#define DEVICE_VERSION_SYMBOL "DEVICE_VERSION:V1.0\r\n"
#define SOFT_VERSION_SYMBOL "SOFT_VERSION:V1.0\r\n"

#define CMD_EM1_ON_SYMBOL "CMD:EM1_ON\r\n"
#define CMD_EM1_OFF_SYMBOL "CMD:EM1_OFF\r\n"
#define CMD_EM2_ON_SYMBOL "CMD:EM2_ON\r\n"
#define CMD_EM2_OFF_SYMBOL "CMD:EM2_OFF\r\n"
#define CMD_M1_FORWARD_SYMBOL "CMD:M1_FORWARD\r\n"
#define CMD_M1_REVERSE_SYMBOL "CMD:M1_REVERSE\r\n"
#define CMD_M1_STOP_SYMBOL "CMD:M1_STOP\r\n"
#define CMD_M2_FORWARD_SYMBOL "CMD:M2_FORWARD\r\n"
#define CMD_M2_REVERSE_SYMBOL "CMD:M2_REVERSE\r\n"
#define CMD_M2_STOP_SYMBOL "CMD:M2_STOP\r\n"
#define CMD_FAULT_OUT_ON_SYMBOL "CMD:FAULT_OUT_ON\r\n"
#define CMD_FAULT_OUT_OFF_SYMBOL "CMD:FAULT_OUT_OFF\r\n"
#define CMD_FLASH_LED_ON_SYMBOL "CMD:FLASH_LED_ON\r\n"
#define CMD_FLASH_LED_OFF_SYMBOL "CMD:FLASH_LED_OFF\r\n"
#define CMD_FCN_LED1_ON_SYMBOL "CMD:FCN_LED1_ON\r\n"
#define CMD_FCN_LED1_OFF_SYMBOL "CMD:FCN_LED1_OFF\r\n"
#define CMD_GET_MONITOR_DATA_SYMBOL "CMD:GET_MONITOR_DATA\r\n"


 enum work_mode_e work_mode = WORK_MODE_NORMAL;
//enum work_mode_e work_mode = WORK_MODE_DEBUG_UART;

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;
ADC_HandleTypeDef hadc2;

UART_HandleTypeDef huart1;


/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for mainTask */
osThreadId_t mainTaskHandle;
const osThreadAttr_t mainTask_attributes = {
  .name = "mainTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for debugTask */
osThreadId_t debugTaskHandle;
const osThreadAttr_t debugTask_attributes = {
  .name = "debugTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for logicTask */
osThreadId_t logicTaskHandle;
const osThreadAttr_t logicTask_attributes = {
  .name = "logicTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* USER CODE BEGIN PV */


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_ADC2_Init(void);
void StartDefaultTask(void *argument);
void monitorTask(void *argument);
void testTask(void *argument);
void logic_task(void *argument);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t rx_date_buffer[RX_BUFFER_SIZE];
uint8_t rx_date_buffer_index = 0;


void uart_sent(uint8_t *pData) 
{
  HAL_UART_Transmit(&huart1, pData, strlen((char*)pData), 1000);
}

int fputc(int ch, FILE *f)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xFFFF);
    return (ch);
}

uint8_t command_match(char *pData)    // 指令匹配
{


  if (strstr(rx_date_buffer, pData) != NULL)
  {
    memset(rx_date_buffer, 0, RX_BUFFER_SIZE);
    rx_date_buffer_index = 0;
    return 1;
  }
  else
  {
    return 0;
  }
}

/**
 * @brief this function is used to handle the command from uart in the work mode of debug.
 *        when the command is matched, the function will return 1, otherwise return 0.
 * 
 * @return uint8_t 
 */

uint8_t uart_command_handle(void)     // 串口指令处理
{

    if(command_match("DEVICE_NAME"))
    {
      uart_sent((uint8_t *)DEVICE_NAME_SYMBOL);
      return 1;
    }
    if(command_match("DEVICE_VERSION"))
    {
      uart_sent((uint8_t *)DEVICE_VERSION_SYMBOL);
      return 1;
    }
    if(command_match("SOFT_VERSION"))
    {
      uart_sent((uint8_t *)SOFT_VERSION_SYMBOL);
      return 1;
    }

    if(command_match(CMD_EM1_ON_SYMBOL))
    {
      em1_enable_set(1);
      uart_sent((uint8_t *)CMD_EM1_ON_SYMBOL);
      return 1;
    }
    if(command_match(CMD_EM1_OFF_SYMBOL))
    {
      em1_enable_set(0);
      uart_sent((uint8_t *)CMD_EM1_OFF_SYMBOL);
      return 1;
    }
    if(command_match(CMD_EM2_ON_SYMBOL))
    {
      em2_enable_set(1);
      uart_sent((uint8_t *)CMD_EM2_ON_SYMBOL);
      return 1;
    }
    if(command_match(CMD_EM2_OFF_SYMBOL))
    {
      em2_enable_set(0);
      uart_sent((uint8_t *)CMD_EM2_OFF_SYMBOL);
      return 1;
    }
    if(command_match(CMD_M1_FORWARD_SYMBOL))
    {
      motor1_forward();
      uart_sent((uint8_t *)CMD_M1_FORWARD_SYMBOL);
      return 1;
    }
    if(command_match(CMD_M1_REVERSE_SYMBOL))
    {
      motor1_reverse();
      uart_sent((uint8_t *)CMD_M1_REVERSE_SYMBOL);
      return 1;
    }
    if(command_match(CMD_M1_STOP_SYMBOL))
    {
      motor1_stop();
      uart_sent((uint8_t *)CMD_M1_STOP_SYMBOL);
      return 1;
    }
    if(command_match(CMD_M2_FORWARD_SYMBOL))
    {
      motor2_forward();
      uart_sent((uint8_t *)CMD_M2_FORWARD_SYMBOL);
      return 1;
    }
    if(command_match(CMD_M2_REVERSE_SYMBOL))
    {
      motor2_reverse();
      uart_sent((uint8_t *)CMD_M2_REVERSE_SYMBOL);
      return 1;
    }
    if(command_match(CMD_M2_STOP_SYMBOL))
    {
      motor2_stop();
      uart_sent((uint8_t *)CMD_M2_STOP_SYMBOL);
      return 1;
    }
    if(command_match(CMD_FAULT_OUT_ON_SYMBOL))
    {
      fault_out_set(1);
      uart_sent((uint8_t *)CMD_FAULT_OUT_ON_SYMBOL);
      return 1;
    }
    if(command_match(CMD_FAULT_OUT_OFF_SYMBOL))
    {
      fault_out_set(0);
      uart_sent((uint8_t *)CMD_FAULT_OUT_OFF_SYMBOL);
      return 1;
    }
    if(command_match(CMD_FLASH_LED_ON_SYMBOL))
    {
      flash_led_set(1);
      uart_sent((uint8_t *)CMD_FLASH_LED_ON_SYMBOL);
      return 1;
    }
    if(command_match(CMD_FLASH_LED_OFF_SYMBOL))
    {
      flash_led_set(0);
      uart_sent((uint8_t *)CMD_FLASH_LED_OFF_SYMBOL);
      return 1;
    }
    if(command_match(CMD_FCN_LED1_ON_SYMBOL))
    {
      fcn_led1_set(1);
      uart_sent((uint8_t *)CMD_FCN_LED1_ON_SYMBOL);
      return 1;
    }
    if(command_match(CMD_FCN_LED1_OFF_SYMBOL))
    {
      fcn_led1_set(0);
      uart_sent((uint8_t *)CMD_FCN_LED1_OFF_SYMBOL);
      return 1;
    }
    if(command_match(CMD_GET_MONITOR_DATA_SYMBOL))
    {

      monitor_updata();

      return 1;
    }

    return 0;
    
}


/**
 * @brief this function is used debug the key in the work mode of debug.
 *       when the key is trigger, the function will change the state of the device.
 * 
 */

void work_mode_debug_key(void)
{
  if(is_key1_trigger() == 1)
  {
    if(get_key1_state() == 0)
    {
      em1_enable_set(1);
    }
    else
    {
      em1_enable_set(0);
    }
  }
  if(is_key2_trigger() == 1)
  {
    if(get_key2_state() == 0)
    {
      em2_enable_set(1);
    }
    else
    {
      em2_enable_set(0);
    }
  }
  if(is_key3_trigger() == 1)
  {
    if(get_key3_state() == 0)
    {
      motor1_forward();
    }
    else
    {
      motor1_reverse();
    }
  }
  if(is_key4_trigger() == 1)
  {
    if(get_key4_state() == 0)
    {
      motor2_forward();
    }
    else
    {
      motor2_reverse();
    }
  }
  if(is_contact1_trigger() == 1)
  {
    if(get_contact1_state() == 0)
    {
      fault_out_set(1);
    }
    else
    {
      fault_out_set(0);
    }
  }
  if(is_contact2_trigger() == 1)
  {
    if(get_contact2_state() == 0)
    {
      flash_led_set(1);
    }
    else
    {
      flash_led_set(0);
    }
  }
  if(is_contact3_trigger() == 1)
  {
    if(get_contact3_state() == 0)
    {
      fcn_led1_set(1);
    }
    else
    {
      fcn_led1_set(0);
    }
  }

}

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
  MX_ADC1_Init();
  MX_USART1_UART_Init();
  MX_ADC2_Init();
  /* USER CODE BEGIN 2 */
	
	__HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);

	
	printf("DCMC Reset\r\n");
  printf("Init OK\r\n");

//  for(uint32_t i = 0; i < 0x000FFFFF; i++)
//  {
//    __NOP();
//  }

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of mainTask */
  mainTaskHandle = osThreadNew(monitorTask, NULL, &mainTask_attributes);    

  /* creation of debugTask */
  debugTaskHandle = osThreadNew(testTask, NULL, &debugTask_attributes);

  /* creation of logicTask */
  logicTaskHandle = osThreadNew(logic_task, NULL, &logicTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  flash_led_set(0);
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();
  /* We should never get here as control is now taken by the scheduler */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ScanConvMode = ADC_SCAN_ENABLE;
  hadc1.Init.ContinuousConvMode = ENABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 2;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_4;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_3;
  sConfig.Rank = ADC_REGULAR_RANK_2;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief ADC2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC2_Init(void)
{

  /* USER CODE BEGIN ADC2_Init 0 */

  /* USER CODE END ADC2_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC2_Init 1 */

  /* USER CODE END ADC2_Init 1 */

  /** Common config
  */
  hadc2.Instance = ADC2;
  hadc2.Init.ScanConvMode = ADC_SCAN_ENABLE;
  hadc2.Init.ContinuousConvMode = ENABLE;
  hadc2.Init.DiscontinuousConvMode = DISABLE;
  hadc2.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc2.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc2.Init.NbrOfConversion = 2;
  if (HAL_ADC_Init(&hadc2) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_8;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_9;
  sConfig.Rank = ADC_REGULAR_RANK_2;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC2_Init 2 */

  /* USER CODE END ADC2_Init 2 */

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
  huart1.Init.BaudRate = 115200;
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
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, EM2_ENABLE_Pin|EM1_ENABLE_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, M1_IN1_Pin|M1_IN2_Pin|M2_IN1_Pin|M2_IN2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, FAULT_Pin|FLASH_LED_Pin|FCN_LED1_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : KEY1_Pin KEY2_Pin KEY3_Pin KEY4_Pin
                           CONTACT1_Pin CONTACT2_Pin */
  GPIO_InitStruct.Pin = KEY1_Pin|KEY2_Pin|KEY3_Pin|KEY4_Pin
                          |CONTACT1_Pin|CONTACT2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : CONTACT3_Pin */
  GPIO_InitStruct.Pin = CONTACT3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(CONTACT3_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : EM2_ENABLE_Pin EM1_ENABLE_Pin */
  GPIO_InitStruct.Pin = EM2_ENABLE_Pin|EM1_ENABLE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : M1_IN1_Pin M1_IN2_Pin M2_IN1_Pin M2_IN2_Pin
                           FAULT_Pin FLASH_LED_Pin FCN_LED1_Pin */
  GPIO_InitStruct.Pin = M1_IN1_Pin|M1_IN2_Pin|M2_IN1_Pin|M2_IN2_Pin
                          |FAULT_Pin|FLASH_LED_Pin|FCN_LED1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);



/* USER CODE BEGIN MX_GPIO_Init_2 */

  HAL_GPIO_WritePin(GPIOB, M1_IN1_Pin|M1_IN2_Pin|M2_IN1_Pin|M2_IN2_Pin, GPIO_PIN_RESET);

  GPIO_InitStruct.Pin = DOOR_STATUS_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(DOOR_STATUS_LED_GPIO_Port, &GPIO_InitStruct);
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    osDelay(10);
  }
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_monitorTask */
/**
* @brief Function implementing the mainTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_monitorTask */
void monitorTask(void *argument)
{
  /* USER CODE BEGIN monitorTask */

  printf("monitorTask start\r\n");

  status_init();

  /* Infinite loop */
  for(;;)
  {
    status_updata();
    
    if(work_mode == WORK_MODE_NORMAL)
    {
      motor_cur_monitor();
      door_auto_action_monitor();

      if(is_all_door_close() == false)
      {
        door_status_led_set(1);
      }
      else
      {
        door_status_led_set(0);
      }
      // wait_ready_mode_timeout_monitor();
    }
    
    osDelay(1);
  }
  /* USER CODE END monitorTask */
}

/* USER CODE BEGIN Header_testTask */
/**
* @brief Function implementing the debugTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_testTask */
void testTask(void *argument)
{
  /* USER CODE BEGIN testTask */
  printf("testTask start\r\n");
  /* Infinite loop */
  for(;;)
  {
    
    if (work_mode == WORK_MODE_DEBUG_KEY)
    {
      work_mode_debug_key();
    }
    else if (work_mode == WORK_MODE_DEBUG_UART)
    {
        uart_command_handle();
    }
    osDelay(10);
  }
  /* USER CODE END testTask */
}

/* USER CODE BEGIN Header_logic_task */
/**
* @brief Function implementing the logicTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_logic_task */
void logic_task(void *argument)
{
  /* USER CODE BEGIN logic_task */
  /* Infinite loop */
  for(;;)
  {
    if(work_mode == WORK_MODE_NORMAL)
    {
      main_ctrl_logic();
    }
    
    osDelay(1);
  }
  /* USER CODE END logic_task */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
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
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
