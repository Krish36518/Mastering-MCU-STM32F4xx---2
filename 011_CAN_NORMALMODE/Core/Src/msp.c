/*
 * msp.c
 *
 *  Created on: Feb 26, 2026
 *      Author: Krish
 */

#include "main.h"
#include "stm32f1xx_hal.h"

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

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim)
{
	//1.Enble the clock for timer
	__HAL_RCC_TIM2_CLK_ENABLE();

	//.Enable IRQ
	HAL_NVIC_EnableIRQ(TIM2_IRQn);

	//Set interrupt priority
	HAL_NVIC_SetPriority(TIM2_IRQn,15,0);
}

void HAL_CAN_MspInit(CAN_HandleTypeDef *hcan)
 {


	  //Enable the CAN clock
	  __HAL_RCC_CAN1_CLK_ENABLE();

	  //GPIO SETTINGS
	  __HAL_RCC_GPIOA_CLK_ENABLE();
	  GPIO_InitTypeDef gpiocan;


	  gpiocan.Mode = GPIO_MODE_AF_PP;
	  gpiocan.Pull = GPIO_PULLUP;
	  gpiocan.Speed = GPIO_SPEED_FREQ_LOW;
	  gpiocan.Pin =  GPIO_PIN_12;

	  HAL_GPIO_Init(GPIOA,&gpiocan);



	  gpiocan.Mode = GPIO_MODE_AF_INPUT;
	  gpiocan.Speed = GPIO_SPEED_FREQ_LOW;
	  gpiocan.Pin =  GPIO_PIN_11;
	  HAL_GPIO_Init(GPIOA,&gpiocan);


	  //ENABLE IRQS
	  HAL_NVIC_EnableIRQ(USB_HP_CAN1_TX_IRQn);
	  HAL_NVIC_EnableIRQ(USB_LP_CAN1_RX0_IRQn);
	  HAL_NVIC_EnableIRQ(CAN1_RX1_IRQn);
	  HAL_NVIC_EnableIRQ(CAN1_SCE_IRQn);

	  //Set priorities
	  HAL_NVIC_SetPriority(USB_HP_CAN1_TX_IRQn, 15, 0);
	  HAL_NVIC_SetPriority(USB_LP_CAN1_RX0_IRQn, 15, 0);
	  HAL_NVIC_SetPriority(CAN1_RX1_IRQn, 15, 0);
	  HAL_NVIC_SetPriority(CAN1_SCE_IRQn, 15, 0);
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
	 gpio_uart.Pull = GPIO_PULLUP;

	 HAL_GPIO_Init(GPIOA,&gpio_uart); //for TX

	 gpio_uart.Pin = GPIO_PIN_3;
	 HAL_GPIO_Init(GPIOA,&gpio_uart); // FOR RX



//3. Enable  IRQ and nvic priority
	 HAL_NVIC_EnableIRQ(USART2_IRQn);
	 HAL_NVIC_SetPriority(USART2_IRQn,15,0);
}
