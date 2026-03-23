#include "stm32f1xx_hal.h"
#include "main.h"
#include <string.h>
#include <stdio.h>


void SystemClock_Config(uint8_t);

void UART2_Init(void);

void Error_handler(void);

void GPIO_Init(void);

UART_HandleTypeDef huart2;
CAN_HandleTypeDef hcan1;


uint8_t clock_freq = SYS_CLOCK_50MHZ;

int main(void)
{

	HAL_Init();

	SystemClock_Config(clock_freq);

	UART2_Init();
	GPIO_Init();

//1.Enable the clock for BackupSram
	__HAL_RCC_PWR_CLK_ENABLE();

//2.Enable backupAccess
	HAL_PWR_EnableBkUpAccess();

//
	HAL_RTCEx_BKUPWrite(&hrtc, RTC_BKP_DR1, 0xABCD);

	while(1);

	return 0;
}


void SystemClock_Config(uint8_t clock_freq)
{
	uint32_t Flatency;
	__HAL_RCC_PWR_CLK_ENABLE();

	RCC_ClkInitTypeDef clk_init;
	RCC_OscInitTypeDef osc_init;

	memset(&clk_init,0,sizeof(clk_init));
	memset(&osc_init,0,sizeof(osc_init));

	osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	osc_init.HSEState = RCC_HSE_ON;
	osc_init.PLL.PLLState = RCC_PLL_ON;
	osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSE;


	switch(clock_freq)
	{
	    /* ================= 24 MHz ================= */
	    case SYS_CLOCK_24MHZ:

	        osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	        osc_init.HSEState = RCC_HSE_ON;
	        osc_init.PLL.PLLState = RCC_PLL_ON;
	        osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	        osc_init.PLL.PLLMUL = RCC_PLL_MUL3;   // 8 × 3 = 24 MHz

	        clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK |
	                             RCC_CLOCKTYPE_PCLK1  | RCC_CLOCKTYPE_PCLK2;

	        clk_init.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
	        clk_init.AHBCLKDivider  = RCC_SYSCLK_DIV1;   // 24 MHz
	        clk_init.APB1CLKDivider = RCC_HCLK_DIV1;     // 24 MHz
	        clk_init.APB2CLKDivider = RCC_HCLK_DIV1;     // 24 MHz

	        Flatency = FLASH_LATENCY_0;
	        break;


	    /* ================= "50 MHz" (Actually 48 MHz) ================= */
	    case SYS_CLOCK_50MHZ:

	        osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	        osc_init.HSEState = RCC_HSE_ON;
	        osc_init.PLL.PLLState = RCC_PLL_ON;
	        osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	        osc_init.PLL.PLLMUL = RCC_PLL_MUL6;   // 8 × 6 = 48 MHz

	        clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK |
	                             RCC_CLOCKTYPE_PCLK1  | RCC_CLOCKTYPE_PCLK2;

	        clk_init.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
	        clk_init.AHBCLKDivider  = RCC_SYSCLK_DIV1;   // 48 MHz
	        clk_init.APB1CLKDivider = RCC_HCLK_DIV2;     // 24 MHz (<=36 max)
	        clk_init.APB2CLKDivider = RCC_HCLK_DIV1;     // 48 MHz

	        Flatency = FLASH_LATENCY_1;
	        break;


	    /* ================= 72 MHz (MAX) ================= */
	    case SYS_CLOCK_72MHZ:

	        osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	        osc_init.HSEState = RCC_HSE_ON;
	        osc_init.PLL.PLLState = RCC_PLL_ON;
	        osc_init.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	        osc_init.PLL.PLLMUL = RCC_PLL_MUL9;   // 8 × 9 = 72 MHz

	        clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK |
	                             RCC_CLOCKTYPE_PCLK1  | RCC_CLOCKTYPE_PCLK2;

	        clk_init.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
	        clk_init.AHBCLKDivider  = RCC_SYSCLK_DIV1;   // 72 MHz
	        clk_init.APB1CLKDivider = RCC_HCLK_DIV2;     // 36 MHz (MAX allowed)
	        clk_init.APB2CLKDivider = RCC_HCLK_DIV1;     // 72 MHz

	        Flatency = FLASH_LATENCY_2;
	        break;


	    default:
	        return;
	}

	HAL_StatusTypeDef status;

	status = HAL_RCC_OscConfig(&osc_init);
	if(status != HAL_OK)
	{
		Error_handler();
	}

	if(HAL_RCC_ClockConfig(&clk_init,Flatency) != HAL_OK)
	{
		Error_handler();
	}

	HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq()/1000);

	HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);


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
void GPIO_Init(void)
{

}
void Error_handler(void)
{
	while(1);
}
