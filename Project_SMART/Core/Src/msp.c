#include "stm32f4xx_hal.h"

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


void  HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htimer)
{
	//1.Enable the clock
	__HAL_RCC_TIM2_CLK_ENABLE();
	//2.Configure Nvic
	HAL_NVIC_EnableIRQ(TIM2_IRQn);
	//3.Set priority
	HAL_NVIC_SetPriority(TIM2_IRQn, 15, 0);
}
void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{

	 GPIO_InitTypeDef gpio_uart;
//1.first enable the clock for uart2
	 __HAL_RCC_USART2_CLK_ENABLE();
	 __HAL_RCC_USART1_CLK_ENABLE();
	 __HAL_RCC_GPIOA_CLK_ENABLE();

	 //IT IS USED TO DISABLE THE USART PERIPHERAL ON SLEEP MODE
	 __HAL_RCC_USART2_CLK_SLEEP_DISABLE();

//2.Do muxing
	 gpio_uart.Pin = GPIO_PIN_2;
	 gpio_uart.Mode = GPIO_MODE_AF_PP;
	 gpio_uart.Speed = GPIO_SPEED_FREQ_LOW;
	 gpio_uart.Pull = GPIO_PULLUP;
	 gpio_uart.Alternate = GPIO_AF7_USART2;

	 HAL_GPIO_Init(GPIOA,&gpio_uart); //for TX

	 gpio_uart.Pin = GPIO_PIN_3;
	 HAL_GPIO_Init(GPIOA,&gpio_uart); // FOR RX

//Connfiguring for usart 1
	 gpio_uart.Mode = GPIO_MODE_AF_PP;
	 gpio_uart.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	 gpio_uart.Pull = GPIO_PULLUP;
	 gpio_uart.Pin = GPIO_PIN_9; //FOR TX
	 gpio_uart.Alternate = GPIO_AF7_USART1;

	 HAL_GPIO_Init(GPIOA,&gpio_uart);

	 gpio_uart.Pin = GPIO_PIN_10;

	 HAL_GPIO_Init(GPIOA,&gpio_uart);

//3. Enable  IRQ and nvic priority
	 HAL_NVIC_EnableIRQ(USART2_IRQn);
	 HAL_NVIC_SetPriority(USART2_IRQn,15,0);

	 HAL_NVIC_EnableIRQ(USART1_IRQn);
	 HAL_NVIC_SetPriority(USART1_IRQn,15,0);
}

