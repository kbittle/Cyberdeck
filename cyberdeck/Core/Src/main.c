/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
  uint8_t sdrEnabled = 0;
  uint8_t sdrFault = 0;
  uint8_t lnaEnabled = 0;
  uint8_t test5vEnabled = 0;
  uint8_t irdEnabled = 0;
  uint8_t irdFault = 0;
  // Debounce bookkeeping for switches
  static uint8_t switch1_last_state = 1;
  static uint32_t switch1_last_debounce_time = 0;
  static uint8_t switch2_last_state = 1;
  static uint32_t switch2_last_debounce_time = 0;
  static uint8_t switch3_last_state = 1;
  static uint32_t switch3_last_debounce_time = 0;
  uint32_t debounce_delay = 50; // ms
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
  /* USER CODE BEGIN 2 */
  HAL_GPIO_WritePin(USER_LED1_GPIO_Port, USER_LED1_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(USER_LED2_GPIO_Port, USER_LED2_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(USER_LED3_GPIO_Port, USER_LED3_Pin, GPIO_PIN_SET);
  HAL_Delay(500);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /*
      * We want a single press to toggle sdrEnabled. The switch is configured
      * as active-low (GPIO_PIN_RESET when pressed). Detect a stable
      * transition from released->pressed (falling edge) after debouncing,
      * and toggle sdrEnabled once per press.
      */
    /* Read current switch states each loop iteration */
    uint8_t switch1_current_state = HAL_GPIO_ReadPin(SWITCH1_NO_GPIO_Port, SWITCH1_NO_Pin);
    uint8_t switch2_current_state = HAL_GPIO_ReadPin(SWITCH2_NO_GPIO_Port, SWITCH2_NO_Pin);
    uint8_t switch3_current_state = HAL_GPIO_ReadPin(SWITCH3_NO_GPIO_Port, SWITCH3_NO_Pin);

    /*
     * We want a single press to toggle the corresponding enabled flag. The
     * switches are active-low (GPIO_PIN_RESET when pressed). Detect a stable
     * falling edge (released->pressed) after debouncing and toggle once.
     */
    if (switch1_current_state != switch1_last_state) {
      switch1_last_debounce_time = HAL_GetTick();
      switch1_last_state = switch1_current_state;
    }
    if ((HAL_GetTick() - switch1_last_debounce_time) > debounce_delay) {
      static uint8_t switch1_last_stable_state = 1; // remembers last stable state
      if (switch1_current_state == GPIO_PIN_RESET && switch1_last_stable_state == GPIO_PIN_SET) {
        sdrEnabled = sdrEnabled ? 0 : 1; // toggle
      }
      switch1_last_stable_state = switch1_current_state;
    }

    /* Switch 2 debounce + toggle (controls TEST_5V_SWITCH) */
    if (switch2_current_state != switch2_last_state) {
      switch2_last_debounce_time = HAL_GetTick();
      switch2_last_state = switch2_current_state;
    }
    if ((HAL_GetTick() - switch2_last_debounce_time) > debounce_delay) {
      static uint8_t switch2_last_stable_state = 1;
      if (switch2_current_state == GPIO_PIN_RESET && switch2_last_stable_state == GPIO_PIN_SET) {
        lnaEnabled = lnaEnabled ? 0 : 1;
      }
      switch2_last_stable_state = switch2_current_state;
    }

    /* Switch 3 debounce + toggle (controls IRD_ENABLE) */
    if (switch3_current_state != switch3_last_state) {
      switch3_last_debounce_time = HAL_GetTick();
      switch3_last_state = switch3_current_state;
    }
    if ((HAL_GetTick() - switch3_last_debounce_time) > debounce_delay) {
      static uint8_t switch3_last_stable_state = 1;
      if (switch3_current_state == GPIO_PIN_RESET && switch3_last_stable_state == GPIO_PIN_SET) {
        irdEnabled = irdEnabled ? 0 : 1;
      }
      switch3_last_stable_state = switch3_current_state;
    }

    // Read TPS faults
    // The TPS2553 asserts FAULT (pulls it low) when:
    // - Overcurrent/short-circuit condition is detected
    // - Thermal shutdown occurs (junction temp too high)
    // - Undervoltage lockout (UVLO) condition prevents proper operation
    // - When the fault clears, the FAULT pin is released (goes high via pull-up).
    sdrFault = HAL_GPIO_ReadPin(SDR_TPS_FLT_GPIO_Port, SDR_TPS_FLT_Pin) == GPIO_PIN_RESET ? 1:0;
    irdFault = HAL_GPIO_ReadPin(IRD_TPS_FLT_GPIO_Port, IRD_TPS_FLT_Pin) == GPIO_PIN_RESET ? 1:0;

    if (sdrFault)
    {
      HAL_GPIO_WritePin(USER_LED1_GPIO_Port, USER_LED1_Pin, GPIO_PIN_RESET);

      // Set LED red
      HAL_GPIO_WritePin(SWITCH1_LED_POS_GPIO_Port, SWITCH1_LED_POS_Pin, GPIO_PIN_SET);
      HAL_GPIO_WritePin(SWITCH1_LED_NEG_GPIO_Port, SWITCH1_LED_NEG_Pin, GPIO_PIN_RESET);

      // Disable SDR
      HAL_GPIO_WritePin(SDR_ENABLE_GPIO_Port, SDR_ENABLE_Pin, GPIO_PIN_RESET);
    }
    else if (sdrEnabled)
    {
      // Set user led 1
      HAL_GPIO_WritePin(USER_LED1_GPIO_Port, USER_LED1_Pin, GPIO_PIN_SET);

      // Set button LED green
      HAL_GPIO_WritePin(SWITCH1_LED_POS_GPIO_Port, SWITCH1_LED_POS_Pin, GPIO_PIN_RESET);
      HAL_GPIO_WritePin(SWITCH1_LED_NEG_GPIO_Port, SWITCH1_LED_NEG_Pin, GPIO_PIN_SET);

      // Enable SDR
      HAL_GPIO_WritePin(SDR_ENABLE_GPIO_Port, SDR_ENABLE_Pin, GPIO_PIN_SET);
    }
    else
    {
      HAL_GPIO_WritePin(USER_LED1_GPIO_Port, USER_LED1_Pin, GPIO_PIN_RESET);

      // Set LED off
      HAL_GPIO_WritePin(SWITCH1_LED_POS_GPIO_Port, SWITCH1_LED_POS_Pin, GPIO_PIN_RESET);
      HAL_GPIO_WritePin(SWITCH1_LED_NEG_GPIO_Port, SWITCH1_LED_NEG_Pin, GPIO_PIN_RESET);

      // Disable SDR
      HAL_GPIO_WritePin(SDR_ENABLE_GPIO_Port, SDR_ENABLE_Pin, GPIO_PIN_RESET);
    }

    /* Switch 2: LNA_ENABLE + SWITCH2 LEDs */
    if (lnaEnabled)
    {
      HAL_GPIO_WritePin(USER_LED2_GPIO_Port, USER_LED2_Pin, GPIO_PIN_SET);
      HAL_GPIO_WritePin(LNA_ENABLE_GPIO_Port, LNA_ENABLE_Pin, GPIO_PIN_SET);
      HAL_GPIO_WritePin(SWITCH2_LED_POS_GPIO_Port, SWITCH2_LED_POS_Pin, GPIO_PIN_RESET);
      HAL_GPIO_WritePin(SWITCH2_LED_NEG_GPIO_Port, SWITCH2_LED_NEG_Pin, GPIO_PIN_SET);
    }
    else
    {
      HAL_GPIO_WritePin(USER_LED2_GPIO_Port, USER_LED2_Pin, GPIO_PIN_RESET);
      HAL_GPIO_WritePin(LNA_ENABLE_GPIO_Port, LNA_ENABLE_Pin, GPIO_PIN_RESET);
      HAL_GPIO_WritePin(SWITCH2_LED_POS_GPIO_Port, SWITCH2_LED_POS_Pin, GPIO_PIN_RESET);
      HAL_GPIO_WritePin(SWITCH2_LED_NEG_GPIO_Port, SWITCH2_LED_NEG_Pin, GPIO_PIN_RESET);
    }

    /* Switch 3: IRD_ENABLE + SWITCH3 LEDs */
    if (irdFault)
    {
      HAL_GPIO_WritePin(USER_LED3_GPIO_Port, USER_LED3_Pin, GPIO_PIN_RESET);

      // Set LED red
      HAL_GPIO_WritePin(SWITCH3_LED_POS_GPIO_Port, SWITCH3_LED_POS_Pin, GPIO_PIN_SET);
      HAL_GPIO_WritePin(SWITCH3_LED_NEG_GPIO_Port, SWITCH3_LED_NEG_Pin, GPIO_PIN_RESET);

      // Disable IRD
      HAL_GPIO_WritePin(IRD_ENABLE_GPIO_Port, IRD_ENABLE_Pin, GPIO_PIN_RESET);
    }
    else if (irdEnabled)
    {
      // Set user led 2
      HAL_GPIO_WritePin(USER_LED3_GPIO_Port, USER_LED3_Pin, GPIO_PIN_SET);

      // Set button LED green
      HAL_GPIO_WritePin(SWITCH3_LED_POS_GPIO_Port, SWITCH3_LED_POS_Pin, GPIO_PIN_RESET);
      HAL_GPIO_WritePin(SWITCH3_LED_NEG_GPIO_Port, SWITCH3_LED_NEG_Pin, GPIO_PIN_SET);

      // Enable IRD
      HAL_GPIO_WritePin(IRD_ENABLE_GPIO_Port, IRD_ENABLE_Pin, GPIO_PIN_SET);
    }
    else
    {
      HAL_GPIO_WritePin(USER_LED3_GPIO_Port, USER_LED3_Pin, GPIO_PIN_RESET);

      // Set LED off
      HAL_GPIO_WritePin(SWITCH3_LED_POS_GPIO_Port, SWITCH3_LED_POS_Pin, GPIO_PIN_RESET);
      HAL_GPIO_WritePin(SWITCH3_LED_NEG_GPIO_Port, SWITCH3_LED_NEG_Pin, GPIO_PIN_RESET);

      // Disable IRD
      HAL_GPIO_WritePin(IRD_ENABLE_GPIO_Port, IRD_ENABLE_Pin, GPIO_PIN_RESET);
    }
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSE;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV8;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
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
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, USER_LED1_Pin|USER_LED2_Pin|USER_LED3_Pin|SWITCH3_LED_NEG_Pin
                          |TEST_5V_SWITCH_Pin|IRD_ENABLE_Pin|LNA_ENABLE_Pin|SDR_ENABLE_Pin
                          |SWITCH3_LED_POS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, SWITCH2_LED_POS_Pin|SWITCH2_LED_NEG_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, SWITCH1_LED_POS_Pin|SWITCH1_LED_NEG_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : IRD_TPS_FLT_Pin SDR_TPS_FLT_Pin SWITCH1_NO_Pin */
  GPIO_InitStruct.Pin = IRD_TPS_FLT_Pin|SDR_TPS_FLT_Pin|SWITCH1_NO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : USER_LED1_Pin USER_LED2_Pin USER_LED3_Pin SWITCH3_LED_NEG_Pin
                           TEST_5V_SWITCH_Pin IRD_ENABLE_Pin LNA_ENABLE_Pin SDR_ENABLE_Pin
                           SWITCH3_LED_POS_Pin */
  GPIO_InitStruct.Pin = USER_LED1_Pin|USER_LED2_Pin|USER_LED3_Pin|SWITCH3_LED_NEG_Pin
                          |TEST_5V_SWITCH_Pin|IRD_ENABLE_Pin|LNA_ENABLE_Pin|SDR_ENABLE_Pin
                          |SWITCH3_LED_POS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : SWITCH2_NO_Pin */
  GPIO_InitStruct.Pin = SWITCH2_NO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(SWITCH2_NO_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : SWITCH2_LED_POS_Pin SWITCH2_LED_NEG_Pin */
  GPIO_InitStruct.Pin = SWITCH2_LED_POS_Pin|SWITCH2_LED_NEG_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : SWITCH1_LED_POS_Pin SWITCH1_LED_NEG_Pin */
  GPIO_InitStruct.Pin = SWITCH1_LED_POS_Pin|SWITCH1_LED_NEG_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : SWITCH3_NO_Pin */
  GPIO_InitStruct.Pin = SWITCH3_NO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(SWITCH3_NO_GPIO_Port, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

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
