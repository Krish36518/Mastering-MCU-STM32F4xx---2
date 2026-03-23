#include "stm32f4xx_hal.h"
#include "main.h"
#include <string.h>


#define TRUE 1
#define FALSE 0
void SystemClock_Config(void);

void UART2_Init(void);

void Error_handler(void);
UART_HandleTypeDef huart2;
uint8_t change_cases(uint8_t rcv);

uint8_t rcv_data;
uint8_t rec_cplt = FALSE;
uint32_t data_buffer[100];

uint32_t count = 0;

char* data = "Krish Khaneja is good\r\n";

int main(void)
{
	HAL_Init();
	SystemClock_Config();
	UART2_Init();


	uint16_t length = strlen(data);
	HAL_UART_Transmit(&huart2,(uint8_t*)data,length,HAL_MAX_DELAY);

	while(rec_cplt != TRUE)
	{
		HAL_UART_Receive_IT(&huart2, &rcv_data, 1);
	}

	while(1);

	return 0;
}

 void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if(rcv_data == '\r')
  {
	  rec_cplt = TRUE;
	  data_buffer[count++] = '\r';
	  HAL_UART_Transmit(&huart2,(uint8_t*)data_buffer,count,HAL_MAX_DELAY);
  }
  else
  {
	  data_buffer[count++] = rcv_data;
  }
}
uint8_t change_cases(uint8_t rcv)
{
	if(rcv >= 'a' && rcv <= 'z')
	{
		rcv = rcv - ('a' - 'A');
	}
	else if(rcv >= 'A' && rcv <= 'Z')
	{
		rcv = rcv + ('a' - 'A');
	}
	return rcv;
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
	huart2.Init.BaudRate = 115200;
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

void Error_handler(void)
{
	while(1);
}
