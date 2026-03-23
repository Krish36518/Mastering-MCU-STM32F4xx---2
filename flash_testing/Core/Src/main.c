#include "stm32f4xx_hal.h"
#include "main.h"
#include <stdio.h>
#include <string.h>

void SystemClock_Config(void);

void Error_handler(void);

void TIM2_Init(void);

void UART2_Init(void);

void GPIO_Init(void);

void GPIO_Analog_Init(void);

UART_HandleTypeDef huart2;

TIM_HandleTypeDef htimer2;

char* msg = "Message transmitting \r\n";

int main(void)
{
	HAL_Init();

	SystemClock_Config();

	UART2_Init();

	GPIO_Init();

	GPIO_Analog_Init();

	TIM2_Init();

	//For sleep on exit
	HAL_PWR_EnableSleepOnExit();

	if(HAL_TIM_Base_Start_IT(&htimer2) != HAL_OK)
	{
		Error_handler();
	}
	while(1);
}

void TIM2_Init(void)
{
	__HAL_RCC_TIM2_CLK_ENABLE();


	htimer2.Instance = TIM2;
	htimer2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htimer2.Init.Prescaler = 8400-1; //Here we have calculated the prescaler by calculations like clcok freq/ (prescaler +1) and then using the whole thing as a divisor to the required time we need to measure and then cehcking whether it is suitable or not
	htimer2.Init.Period = 100-1;//This is also calculated in same way as above and -1 is added as it counts one more at a time

	if(HAL_TIM_Base_Init(&htimer2) != HAL_OK)
	{
		Error_handler();
	}
}
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
    * in the RCC_OscInitTypeDef structure.
    *
    * HSE = 25 MHz (Blackpill), PLL to 84 MHz SYSCLK
    * VCO = (HSE / M) * N = (25 / 25) * 336 = 336 MHz
    * SYSCLK = VCO / P = 336 / 4 = 84 MHz
    * USB/48 MHz = VCO / Q = 336 / 7 = 48 MHz
    */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_OFF;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 7;

  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK  |
                                RCC_CLOCKTYPE_SYSCLK|
                                RCC_CLOCKTYPE_PCLK1 |
                                RCC_CLOCKTYPE_PCLK2;

  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;  // 84 MHz
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;         // HCLK  = 84 MHz
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;          // APB1 = 42 MHz
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;          // APB2 = 84 MHz

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_handler();
  }

  /* Optional: make sure SysTick uses HCLK and has proper priority for FreeRTOS */
  HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq() / 1000);
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
  HAL_NVIC_SetPriority(SysTick_IRQn, 15, 0);
}
void UART2_Init(void)
{

	huart2.Instance = USART2;
	huart2.Init.BaudRate = 460800;
	huart2.Init.WordLength = UART_WORDLENGTH_8B;
	huart2.Init.StopBits = UART_STOPBITS_1 ;
	huart2.Init.Parity = UART_PARITY_NONE;
	huart2.Init.Mode = UART_MODE_TX_RX;
	huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	if((HAL_UART_Init(&huart2)) != HAL_OK)
	{
		Error_handler();
	}
}
void Error_handler()
{
	HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_9);
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

	HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
}

void GPIO_Init(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();
	GPIO_InitTypeDef gpioled;
	gpioled.Pin = GPIO_PIN_0;
	gpioled.Mode = GPIO_MODE_OUTPUT_PP;
	//gpioled.Pull = GPIO_PULLUP;

	HAL_GPIO_Init(GPIOA,&gpioled);
}

void GPIO_Analog_Init(void)
{
	GPIO_InitTypeDef gpioAnalog;

	uint32_t pins = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5 |
			GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 |
			GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_15 ;
	gpioAnalog.Pin = pins;
	gpioAnalog.Mode = GPIO_MODE_ANALOG;

	HAL_GPIO_Init(GPIOA,&gpioAnalog);

}






