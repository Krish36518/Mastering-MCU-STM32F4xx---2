#include "stm32f4xx_hal.h"
#include "main.h"
#include <string.h>
#include <stdio.h>


void SystemClock_Config(uint8_t);
void GPIO_LED_Init(void);
void Error_handler(void);

void TIM2_Init(void);

TIM_HandleTypeDef htimer2;

int main(void)
{
	HAL_Init();

	SystemClock_Config(SYS_CLOCK_50MHZ);

	TIM2_Init();

	GPIO_LED_Init();

	if(HAL_TIM_PWM_Start(&htimer2,TIM_CHANNEL_1) != HAL_OK)
	{
		Error_handler();
	}
	if(HAL_TIM_PWM_Start(&htimer2,TIM_CHANNEL_2) != HAL_OK)
	{
		Error_handler();
	}
	if(HAL_TIM_PWM_Start(&htimer2,TIM_CHANNEL_3) != HAL_OK)
	{
		Error_handler();
	}
	if(HAL_TIM_PWM_Start(&htimer2,TIM_CHANNEL_4) != HAL_OK)
	{
		Error_handler();
	}


	while(1);

	return(0);


}

void TIM2_Init(void)
{
	TIM_OC_InitTypeDef tim2pwm;

	__HAL_RCC_TIM2_CLK_ENABLE();

	htimer2.Instance = TIM2;
	htimer2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htimer2.Init.Prescaler = 4999;
	htimer2.Init.Period = 10000 - 1; //these are settings for 1s wave

	if(HAL_TIM_PWM_Init(&htimer2) != HAL_OK)
	{
		Error_handler();
	}

	memset(&tim2pwm,0,sizeof(tim2pwm));

	tim2pwm.OCMode = TIM_OCMODE_PWM1;
	tim2pwm.OCPolarity = TIM_OCNPOLARITY_HIGH;

	tim2pwm.Pulse = (htimer2.Init.Period) * 25/100;
	if(HAL_TIM_PWM_ConfigChannel(&htimer2,&tim2pwm,TIM_CHANNEL_1) != HAL_OK)
	{
		Error_handler();
	}

	tim2pwm.Pulse = (htimer2.Init.Period) * 45/100;
	if(HAL_TIM_PWM_ConfigChannel(&htimer2,&tim2pwm,TIM_CHANNEL_2) != HAL_OK)
	{
		Error_handler();
	}

	tim2pwm.Pulse = (htimer2.Init.Period) * 75/100;
	if(HAL_TIM_PWM_ConfigChannel(&htimer2,&tim2pwm,TIM_CHANNEL_3) != HAL_OK)
	{
		Error_handler();
	}

	tim2pwm.Pulse = (htimer2.Init.Period) * 90/100;
	if(HAL_TIM_PWM_ConfigChannel(&htimer2,&tim2pwm,TIM_CHANNEL_4) != HAL_OK)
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



void Error_handler(void)
{
	while(1);
}
