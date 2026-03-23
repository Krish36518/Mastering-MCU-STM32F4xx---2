/*
 * msp.c
 *
 *  Created on: Jan 5, 2026
 *      Author: Krish
 */


#include "main.h"
extern void Error_handler(void);

void HAL_MspInit(void)
{
	//1.Set up the priority grouping
	HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);

	//2.Enable the required system exceptions
	SCB->SHCSR |= 0X7 << 16; //USAGE FAULT,MEMORY FAULT AND BUS FAULT ENABLED
	//3.configure priority fir system exceptions
	HAL_NVIC_SetPriority(MemoryManagement_IRQn, 0, 0);
	HAL_NVIC_SetPriority(UsageFault_IRQn, 0, 0);
	HAL_NVIC_SetPriority(BusFault_IRQn, 0, 0);

}
void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{

	 GPIO_InitTypeDef gpio_uart;
//1.first enable the clock for uart2
	 __HAL_RCC_USART2_CLK_ENABLE();
	 __HAL_RCC_GPIOA_CLK_ENABLE();
//2.Do muxing
	 gpio_uart.Pin = GPIO_PIN_2;
	 gpio_uart.Mode = GPIO_MODE_AF_PP;
	 gpio_uart.Speed = GPIO_SPEED_FREQ_LOW;
	 gpio_uart.Alternate = GPIO_AF7_USART2;
	 gpio_uart.Pull = GPIO_PULLUP;

	 HAL_GPIO_Init(GPIOA,&gpio_uart); //for TX

	 gpio_uart.Pin = GPIO_PIN_3;
	 HAL_GPIO_Init(GPIOA,&gpio_uart); // FOR RX



//3. Enable  IRQ and nvic priority
	 HAL_NVIC_EnableIRQ(USART2_IRQn);
	 HAL_NVIC_SetPriority(USART2_IRQn,15,0);
}
void HAL_RTC_MspInit(RTC_HandleTypeDef *hrtc)
{

	__HAL_RCC_PWR_CLK_ENABLE();
	HAL_PWR_EnableBkUpAccess();
	RCC_OscInitTypeDef rcc_osc = {0};
	RCC_PeriphCLKInitTypeDef rcc_peri = {0};

	//1.Enable the LSE CLOCK
	rcc_osc.OscillatorType = RCC_OSCILLATORTYPE_LSI;
	rcc_osc.LSIState = RCC_LSI_ON;
	rcc_osc.PLL.PLLState = RCC_PLL_NONE;

	if(HAL_RCC_OscConfig(&rcc_osc) != HAL_OK)
	{
		Error_handler();
	}

	//2.Set the RTC CLOCK
	rcc_peri.PeriphClockSelection = RCC_PERIPHCLK_RTC;
	rcc_peri.RTCClockSelection = RCC_RTCCLKSOURCE_LSI;
	if(HAL_RCCEx_PeriphCLKConfig(&rcc_peri) != HAL_OK)
	{
		Error_handler();
	}

	//3.Enable RTC
	__HAL_RCC_RTC_ENABLE();

	//Enable irq for alarm
	HAL_NVIC_SetPriority(RTC_Alarm_IRQn,15,0);
	HAL_NVIC_EnableIRQ(RTC_Alarm_IRQn);
}
