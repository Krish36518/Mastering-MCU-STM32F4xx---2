#include "stm32f4xx_hal.h"
#include "main.h"
#include <string.h>
#include <stdio.h>


void SystemClock_Config(uint8_t);
void GPIO_Button_Init(void);
void Error_handler(void);
void UART2_Init(void);
void RTC_Init(void);
void RTC_Calendar_Init(void);
char* getday(uint8_t no);

UART_HandleTypeDef huart2;
RTC_HandleTypeDef hrtc;
void RTC_AlarmConfig(void);

char* msg2;
int main(void)
{
	HAL_Init();

	SystemClock_Config(SYS_CLOCK_50MHZ);

	GPIO_Button_Init();

	UART2_Init();

	RTC_Init();

/*	if(__HAL_PWR_GET_FLAG(PWR_FLAG_SB) != RESET)
	{
		__HAL_PWR_CLEAR_FLAG(PWR_FLAG_SB);
		__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);
		printsmg("Woke up from standby mode\r\n");
		HAL_GPIO_EXTI_Callback(0);
	}
	*/
	//RTC_Calendar_Init();


//	HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN1);

//	printsmg("Entering standby\r\n");
	//HAL_PWR_EnterSTANDBYMode();

	while(1);

	return(0);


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
void RTC_Init(void)
{
	hrtc.Instance = RTC;
	hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
	hrtc.Init.AsynchPrediv = 0x7F;
	hrtc.Init.SynchPrediv = 0xFF;
	hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
	hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_LOW ;
	hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;

	if(HAL_RTC_Init(&hrtc) != HAL_OK)
	{
		Error_handler();
	}
}


void Error_handler(void)
{
	while(1);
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
void GPIO_Button_Init(void)
{
	GPIO_InitTypeDef buttongpio;
	__HAL_RCC_GPIOA_CLK_ENABLE();

	buttongpio.Pin = GPIO_PIN_0;
	buttongpio.Mode = GPIO_MODE_IT_FALLING;
	buttongpio.Pull = GPIO_PULLUP;

	HAL_GPIO_Init(GPIOA,&buttongpio);

	HAL_NVIC_EnableIRQ(EXTI0_IRQn);
	HAL_NVIC_SetPriority(EXTI0_IRQn,15,0);

	GPIO_InitTypeDef ledgpio;
	__HAL_RCC_GPIOC_CLK_ENABLE();

	ledgpio.Pin = GPIO_PIN_13;
	ledgpio.Mode = GPIO_MODE_OUTPUT_PP;
	//ledgpio.Pull = GPIO_PULLUP;

	HAL_GPIO_Init(GPIOC,&ledgpio);

}
void RTC_Calendar_Init(void)
{
	RTC_TimeTypeDef hrtc_time;
	RTC_DateTypeDef hrtc_date;

	hrtc_time.Hours = 12;
	hrtc_time.Minutes = 44;
	hrtc_time.Seconds = 50;
	hrtc_time.TimeFormat = RTC_HOURFORMAT_24;

	if(HAL_RTC_SetTime(&hrtc,&hrtc_time,RTC_FORMAT_BIN) != HAL_OK)
	{
		Error_handler();
	}

	hrtc_date.WeekDay = RTC_WEEKDAY_MONDAY;
	hrtc_date.Month = RTC_MONTH_APRIL;
	hrtc_date.Date = 18;
	hrtc_date.Year = 5;

	if(HAL_RTC_SetDate(&hrtc,&hrtc_date, RTC_FORMAT_BIN) != HAL_OK)
	{
		Error_handler();
	}
}
char* getday(uint8_t no)
{
	char *weekdays[]= {"Monday","Tuesday","Wednesday","Thursday","Friday","Saturday","Sunday"};
	return weekdays[no-1];
}



void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	RTC_Calendar_Init();

	char msg[60];
	char msg1[60];

	RTC_TimeTypeDef RTC_ReadTime;
	RTC_DateTypeDef RTC_ReadDate;

	HAL_RTC_GetTime(&hrtc, &RTC_ReadTime, RTC_FORMAT_BIN);
	HAL_RTC_GetDate(&hrtc, &RTC_ReadDate, RTC_FORMAT_BIN);

	sprintf(msg,"Current time is %02d : %02d : %02d \r\n",RTC_ReadTime.Hours,RTC_ReadTime.Minutes,RTC_ReadTime.Seconds);
	sprintf(msg1,"Current date is %02d-%02d-%02d <%s> \r\n",RTC_ReadDate.Date,RTC_ReadDate.Month,RTC_ReadDate.Year,getday(RTC_ReadDate.WeekDay));

	HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
	HAL_UART_Transmit(&huart2,(uint8_t*)msg1,strlen(msg1),HAL_MAX_DELAY);

	RTC_AlarmConfig();
}
void RTC_AlarmConfig(void)
{
	//Setting alarm for xx:45:09 for every hour that is
	RTC_AlarmTypeDef halarm;

	memset(&halarm,0,sizeof(halarm));

	HAL_RTC_DeactivateAlarm(&hrtc, RTC_ALARM_A);

	halarm.Alarm = RTC_ALARM_A;
	halarm.AlarmTime.Minutes = 45;
	halarm.AlarmTime.Seconds = 9;
	halarm.AlarmMask = RTC_ALARMMASK_HOURS | RTC_ALARMMASK_DATEWEEKDAY;
	halarm.AlarmSubSecondMask = RTC_ALARMSUBSECONDMASK_NONE;


	if(HAL_RTC_SetAlarm_IT(&hrtc, &halarm,RTC_FORMAT_BIN) != HAL_OK)
	{
		Error_handler();
	}
	msg2 = "Alarm set successfully \r\n";
	HAL_UART_Transmit(&huart2, (uint8_t*)msg2,strlen(msg2),HAL_MAX_DELAY);

}
void HAL_RTC_AlarmAEventCallback(RTC_HandleTypeDef *hrtc)
{
	msg2 = "Alarm Baj raha hau bhai \r\n";;
	HAL_UART_Transmit(&huart2, (uint8_t*)msg2,strlen(msg2),HAL_MAX_DELAY);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,GPIO_PIN_RESET);
	HAL_Delay(3000);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,GPIO_PIN_SET);
}
