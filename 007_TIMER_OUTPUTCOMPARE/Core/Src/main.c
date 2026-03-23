#include "stm32f4xx_hal.h"
#include "main.h"
#include <string.h>
#include <stdio.h>


void SystemClock_Config(uint8_t);
void GPIO_LED_Init(void);
void Error_handler(void);

void TIM2_Init(void);

uint32_t ccr_content;

uint32_t pulse1 = 25000;
uint32_t pulse2 = 12500;
uint32_t pulse3 = 6250;
uint32_t pulse4 = 3125;

TIM_HandleTypeDef htimer2;

int main(void)
{
	HAL_Init();

	SystemClock_Config(SYS_CLOCK_50MHZ);

	TIM2_Init();

	GPIO_LED_Init();

	if(HAL_TIM_OC_Start_IT(&htimer2,TIM_CHANNEL_1) != HAL_OK)
	{
		Error_handler();
	}
	if(HAL_TIM_OC_Start_IT(&htimer2,TIM_CHANNEL_2) != HAL_OK)
	{
		Error_handler();
	}
	if(HAL_TIM_OC_Start_IT(&htimer2,TIM_CHANNEL_3) != HAL_OK)
	{
		Error_handler();
	}
	if(HAL_TIM_OC_Start_IT(&htimer2,TIM_CHANNEL_4) != HAL_OK)
	{
		Error_handler();
	}


	while(1);

	return(0);


}

void TIM2_Init(void)
{

	TIM_OC_InitTypeDef tim2oc_init;

	__HAL_RCC_TIM2_CLK_ENABLE();

	htimer2.Instance = TIM2;
	htimer2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htimer2.Init.Prescaler = 1; //Here we have calculated the prescaler by calculations like clcok freq/ (prescaler +1) and then using the whole thing as a divisor to the required time we need to measure and then cehcking whether it is suitable or not
	htimer2.Init.Period = 0xFFFFFFFF;//This is also calculated in same way as above and -1 is added as it counts one more at a time

	if(HAL_TIM_Base_Init(&htimer2) != HAL_OK)
	{
		Error_handler();
	}



	tim2oc_init.OCMode = TIM_OCMODE_TOGGLE;
	tim2oc_init.OCPolarity = TIM_OCNPOLARITY_HIGH;

	tim2oc_init.Pulse = pulse1;

	if(HAL_TIM_OC_ConfigChannel(&htimer2,&tim2oc_init,TIM_CHANNEL_1) != HAL_OK)
	{
		Error_handler();
	}

	tim2oc_init.Pulse = pulse2;

	if(HAL_TIM_OC_ConfigChannel(&htimer2,&tim2oc_init,TIM_CHANNEL_2) != HAL_OK)
	{
		Error_handler();
	}

	tim2oc_init.Pulse = pulse3;

	if(HAL_TIM_OC_ConfigChannel(&htimer2,&tim2oc_init,TIM_CHANNEL_3) != HAL_OK)
	{
		Error_handler();
	}

	tim2oc_init.Pulse = pulse4;

	if(HAL_TIM_OC_ConfigChannel(&htimer2,&tim2oc_init,TIM_CHANNEL_4) != HAL_OK)
	{
		Error_handler();
	}



}

void GPIO_LED_Init(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();
	GPIO_InitTypeDef gpioled;
	gpioled.Pin = GPIO_PIN_5;
	gpioled.Mode = GPIO_MODE_OUTPUT_PP;
	gpioled.Pull = GPIO_PULLUP;

	HAL_GPIO_Init(GPIOA,&gpioled);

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
	case SYS_CLOCK_50MHZ:
		osc_init.PLL.PLLM = 25;
		osc_init.PLL.PLLN = 100;
		osc_init.PLL.PLLP = 2;

		clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
		clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
		clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
		clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

		Flatency = FLASH_ACR_LATENCY_1WS;

		break;
	case SYS_CLOCK_84MHZ:
		osc_init.PLL.PLLM = 25;
		osc_init.PLL.PLLN = 168;
		osc_init.PLL.PLLP = 2;

		clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
		clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		clk_init.AHBCLKDivider = RCC_SYSCLK_DIV1;
		clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
		clk_init.APB2CLKDivider = RCC_HCLK_DIV2;

		Flatency = FLASH_ACR_LATENCY_2WS;
		break;
	case SYS_CLOCK_120MHZ:
		osc_init.PLL.PLLM = 25;
		osc_init.PLL.PLLN = 240;
		osc_init.PLL.PLLP = 2;

		clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
		clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		clk_init.AHBCLKDivider = RCC_SYSCLK_DIV2;
		clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
		clk_init.APB2CLKDivider = RCC_HCLK_DIV1;

		Flatency = FLASH_ACR_LATENCY_3WS;
		break;


	case SYS_CLOCK_180MHZ:
		__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);


		osc_init.PLL.PLLM = 25;
		osc_init.PLL.PLLN = 360;
		osc_init.PLL.PLLP = 2;

		clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
		clk_init.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
		clk_init.AHBCLKDivider = RCC_SYSCLK_DIV2;
		clk_init.APB1CLKDivider = RCC_HCLK_DIV2;
		clk_init.APB2CLKDivider = RCC_HCLK_DIV1;

		Flatency = FLASH_ACR_LATENCY_3WS;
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

void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
	{
		ccr_content = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_1,ccr_content + pulse1);
	}
	if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)
	{
		ccr_content = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_2,ccr_content + pulse2);
	}
	if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3)
	{
		ccr_content = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_3);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_3,ccr_content + pulse3);
	}
	if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_4)
	{
		ccr_content = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_4);
		__HAL_TIM_SET_COMPARE(htim,TIM_CHANNEL_4,ccr_content + pulse4);
	}
}


void Error_handler(void)
{
	while(1);
}
