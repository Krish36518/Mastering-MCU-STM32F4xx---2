#include "stm32f4xx_hal.h"
#include "main.h"
#include <string.h>
#include <stdio.h>


void SystemClock_Config(uint8_t);

//void LSE_config(void);

void Error_handler(void);

void TIM2_Init(void);

TIM_HandleTypeDef htimer2;
TIM_HandleTypeDef htimer3;

volatile uint8_t is_capture = FALSE;
volatile uint32_t captures[2] = {0};
volatile uint8_t count = 1;
uint32_t cap_diff;

double timer2_cntfreq = 0;
double timer2_cntres = 0;
double user_signal_time_period = 0;
double user_signalfreq = 0;

void TIM3_Init(void);

int main(void)
{
	HAL_Init();

	SystemClock_Config(SYS_CLOCK_50MHZ);

	TIM3_Init();

	TIM2_Init();

	HAL_TIM_Base_Start_IT(&htimer3);

	HAL_RCC_MCOConfig(RCC_MCO1, RCC_MCO1SOURCE_HSE, RCC_MCODIV_1);

	HAL_TIM_IC_Start_IT(&htimer2, TIM_CHANNEL_1);


	while(1)
	{
		if(is_capture)
		{
			if(captures[1] > captures[0])
				cap_diff = captures[1] - captures[0];
			else
				cap_diff = (0xFFFFFFFF - captures[0]) + captures[1];

		timer2_cntfreq =  HAL_RCC_GetPCLK1Freq() * 2/ (htimer2.Init.Prescaler +1);
		timer2_cntres = 1/timer2_cntfreq;
		user_signal_time_period =  cap_diff *timer2_cntres;
		user_signalfreq = 1/user_signal_time_period;

		is_capture = FALSE;
		}
	}

	return 0;
}

void TIM2_Init(void)
{
	TIM_IC_InitTypeDef htimer2_ic;

	htimer2.Instance = TIM2;
	htimer2.Init.CounterMode = TIM_COUNTERMODE_UP;
	htimer2.Init.Prescaler = 1;
	htimer2.Init.Period = 0xFFFFFFFF;

	if(HAL_TIM_IC_Init(&htimer2) != HAL_OK)
	{
		Error_handler();
	}
	htimer2_ic.ICFilter = 8;
	htimer2_ic.ICPolarity = TIM_ICPOLARITY_RISING;
	htimer2_ic.ICPrescaler = TIM_ICPSC_DIV1;
	htimer2_ic.ICSelection = TIM_ICSELECTION_DIRECTTI;

	if(HAL_TIM_IC_ConfigChannel(&htimer2, &htimer2_ic,TIM_CHANNEL_1 ) != HAL_OK)
	{
		Error_handler();
	}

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
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(! is_capture)
	{
		if(count == 1)
		{
			captures[0] = __HAL_TIM_GET_COMPARE(htim,TIM_CHANNEL_1);
			count++;
		}
		else if(count == 2)
		{
			captures[1] = __HAL_TIM_GET_COMPARE(htim,TIM_CHANNEL_1);
			count = 1;
			is_capture = TRUE;
		}
	}
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_6);
}
void LSE_config(void)
{
//	RCC_OscInitTypeDef osc_init;
//	memset(&osc_init,0,sizeof(osc_init));
//	osc_init.OscillatorType = RCC_OSCILLATORTYPE_LSE;
//	osc_init.LSEState = RCC_LSE_ON;
//	HAL_StatusTypeDef status;
//
//	status = HAL_RCC_OscConfig(&osc_init);
//	if(status != HAL_OK)
//	{
//		Error_handler();
//	}
//	HAL_RCC_MCOConfig(RCC_MCO1, RCC_MCO1SOURCE_HSI, RCC_MCODIV_4);

}
void TIM3_Init(void)
{
	__HAL_RCC_TIM3_CLK_ENABLE();


	htimer3.Instance = TIM3;
	htimer3.Init.CounterMode = TIM_COUNTERMODE_UP;
	htimer3.Init.Prescaler = 9; //Here we have calculated the prescaler by calculations like clcok freq/ (prescaler +1) and then using the whole thing as a divisor to the required time we need to measure and then cehcking whether it is suitable or not
	htimer3.Init.Period = 50-1;//This is also calculated in same way as above and -1 is added as it counts one more at a time

	if(HAL_TIM_Base_Init(&htimer3) != HAL_OK)
	{
		Error_handler();
	}
}
void Error_handler(void)
{
	while(1);
}
void GPIO_LED_Init(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();
	GPIO_InitTypeDef gpioled;
	gpioled.Pin = GPIO_PIN_6;
	gpioled.Mode = GPIO_MODE_OUTPUT_PP;
	gpioled.Pull = GPIO_PULLUP;

	HAL_GPIO_Init(GPIOA,&gpioled);

}
