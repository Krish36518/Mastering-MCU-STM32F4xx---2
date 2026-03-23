#include "stm32f4xx_hal.h"
#include "main.h"
#include <string.h>
#include <stdio.h>


void SystemClock_Config(void);
void GPIO_LED_Init(void);

void Error_handler(void);

void TIM3_Init(void);

TIM_HandleTypeDef htimer3;

int main(void)
{
	HAL_Init();

	SystemClock_Config();

	TIM3_Init();

	GPIO_LED_Init();

	//Start the timer
	HAL_TIM_Base_Start(&htimer3);
	while(1)
	{

		while(!(TIM3->SR & TIM_SR_UIF));
		//User controls here
		TIM3->SR = 0;
		HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_0);

	}


}

void TIM3_Init(void)
{
	__HAL_RCC_TIM3_CLK_ENABLE();


	htimer3.Instance = TIM3;
	htimer3.Init.CounterMode = TIM_COUNTERMODE_UP;
	htimer3.Init.Prescaler = 24; //Here we have calculated the prescaler by calculations like clcok freq/ (prescaler +1) and then using the whole thing as a divisor to the required time we need to measure and then cehcking whether it is suitable or not
	htimer3.Init.Period = 6400-1;//This is also calculated in same way as above and -1 is added as it counts one more at a time

	if(HAL_TIM_Base_Init(&htimer3) != HAL_OK)
	{
		Error_handler();
	}
}

void GPIO_LED_Init(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();
	GPIO_InitTypeDef gpioled;
	gpioled.Pin = GPIO_PIN_0;
	gpioled.Mode = GPIO_MODE_OUTPUT_PP;
	gpioled.Pull = GPIO_PULLUP;

	HAL_GPIO_Init(GPIOA,&gpioled);

}

void SystemClock_Config()
{


}


void Error_handler(void)
{
	while(1);
}
