/*
 * main.c
 *
 *  Created on: Feb 26, 2026
 *      Author: Krish

 */

#include "stm32f1xx_hal.h"
#include "main.h"
#include <string.h>
#include <stdio.h>


void SystemClock_Config(uint8_t);

void UART2_Init(void);

void Timer_Init(void);

void Error_handler(void);

void GPIO_Init(void);

void CAN1_Init(void);

void UART2_Init(void);

void CAN_Filter_Config(void);

void CAN1_Tx(void);

void Send_Response(uint8_t StdId);
void Manage_Led(uint8_t led);

CAN_HandleTypeDef hcan1;

TIM_HandleTypeDef htimer2;

UART_HandleTypeDef huart2;

uint8_t clock_freq = SYS_CLOCK_50MHZ;

uint8_t req_count = 0;


int main()
{
	HAL_Init();

	SystemClock_Config(clock_freq);

	GPIO_Init();

	Timer_Init();

	UART2_Init();

	CAN1_Init();

	CAN_Filter_Config();

	if(HAL_CAN_ActivateNotification(&hcan1, CAN_IT_TX_MAILBOX_EMPTY | CAN_IT_RX_FIFO0_MSG_PENDING | CAN_IT_BUSOFF) != HAL_OK)
	{
		Error_handler();
	}

	HAL_TIM_Base_Start_IT(&htimer2);

	if(HAL_CAN_Start(&hcan1) != HAL_OK) // to make can controller get back to its normal mode.
	{
		Error_handler();
	}


	while(1);

	return 0;

}
void Timer_Init(void)
{
    htimer2.Instance = TIM2;
    htimer2.Init.Prescaler = 8000 - 1;
    htimer2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htimer2.Init.Period = 1000 - 1;
    htimer2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htimer2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    if(HAL_TIM_Base_Init(&htimer2) != HAL_OK)
    {
        Error_handler();
    }
}
void Error_handler(void)
{

}
uint8_t message;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

	uint32_t TxMailBox;
    if(htim->Instance == TIM2)
    {

    	if(req_count == 4)
    	{
    		CAN_TxHeaderTypeDef hcantx;

    		hcantx.DLC = 2;
    		hcantx.StdId = 0x651;
    		hcantx.IDE = CAN_ID_STD;
    		hcantx.RTR = CAN_RTR_REMOTE;

    		if(HAL_CAN_AddTxMessage(&hcan1,&hcantx,&message,&TxMailBox) != HAL_OK)
    		{
    			Error_handler();
    		}
    		req_count = 0;
    	}
    	else
    	{
    		CAN1_Tx();
    		req_count++;
    	}
    }
}
void SystemClock_Config(uint8_t clock_freq)
{
    RCC_OscInitTypeDef osc_init;
    RCC_ClkInitTypeDef clk_init;

    memset(&osc_init, 0, sizeof(osc_init));
    memset(&clk_init, 0, sizeof(clk_init));

    // 1️⃣ Enable HSI (Internal 8 MHz)
    osc_init.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    osc_init.HSIState = RCC_HSI_ON;
    osc_init.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    osc_init.PLL.PLLState = RCC_PLL_NONE;   // No PLL

    if(HAL_RCC_OscConfig(&osc_init) != HAL_OK)
    {
        Error_handler();
    }

    // 2️⃣ Select HSI as System Clock
    clk_init.ClockType = RCC_CLOCKTYPE_SYSCLK |
                         RCC_CLOCKTYPE_HCLK   |
                         RCC_CLOCKTYPE_PCLK1  |
                         RCC_CLOCKTYPE_PCLK2;

    clk_init.SYSCLKSource   = RCC_SYSCLKSOURCE_HSI;
    clk_init.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    clk_init.APB1CLKDivider = RCC_HCLK_DIV1;
    clk_init.APB2CLKDivider = RCC_HCLK_DIV1;

    if(HAL_RCC_ClockConfig(&clk_init, FLASH_LATENCY_0) != HAL_OK)
    {
        Error_handler();
    }
}
void GPIO_Init(void)
{
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();

	GPIO_InitTypeDef hgpio;
	// 1. Clear the structure to avoid garbage values from the stack
	memset(&hgpio, 0, sizeof(hgpio));

	hgpio.Pin = GPIO_PIN_13;
	hgpio.Mode = GPIO_MODE_OUTPUT_PP;
	hgpio.Pull = GPIO_NOPULL; // NOPULL is fine for Push-Pull outputs

	// 2. THIS IS REQUIRED FOR STM32F1 OUTPUTS!
	hgpio.Speed = GPIO_SPEED_FREQ_LOW;

	HAL_GPIO_Init(GPIOC, &hgpio);

	hgpio.Pin = GPIO_PIN_5;
	HAL_GPIO_Init(GPIOB, &hgpio);

	hgpio.Pin = GPIO_PIN_6;
	HAL_GPIO_Init(GPIOB, &hgpio);

	hgpio.Pin = GPIO_PIN_7;
	HAL_GPIO_Init(GPIOB, &hgpio);

	hgpio.Pin = GPIO_PIN_8;
	HAL_GPIO_Init(GPIOB, &hgpio);


}
void CAN1_Init(void)
{
	hcan1.Instance = CAN1;
	hcan1.Init.Mode = CAN_MODE_NORMAL;
	hcan1.Init.AutoWakeUp = DISABLE;
	hcan1.Init.AutoRetransmission = ENABLE;
	hcan1.Init.AutoBusOff = DISABLE;
	hcan1.Init.ReceiveFifoLocked = DISABLE;
	hcan1.Init.TransmitFifoPriority = DISABLE;
	hcan1.Init.TimeTriggeredMode = DISABLE;

	//CAN bit timing settings

	hcan1.Init.Prescaler = 3;
	hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
	hcan1.Init.TimeSeg1 = CAN_BS1_13TQ;
	hcan1.Init.TimeSeg2 = CAN_BS2_2TQ;

	if( HAL_CAN_Init(&hcan1) != HAL_OK)
	{
		Error_handler();
	}

}

void CAN_Filter_Config(void)
{
	CAN_FilterTypeDef hcanfilter;

	hcanfilter.FilterActivation = CAN_FILTER_ENABLE;
	hcanfilter.FilterBank = 0;
	hcanfilter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
	hcanfilter.FilterIdHigh = 0x0000;
	hcanfilter.FilterIdLow = 0x0000;
	hcanfilter.FilterMaskIdHigh = 0x0000;
	hcanfilter.FilterMaskIdLow = 0x0000;
	hcanfilter.FilterMode = CAN_FILTERMODE_IDMASK;
	hcanfilter.FilterScale = CAN_FILTERSCALE_32BIT;

	if(HAL_CAN_ConfigFilter(&hcan1,&hcanfilter) != HAL_OK)
	{
		Error_handler();
	}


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

void HAL_CAN_TxMailbox0CompleteCallback(CAN_HandleTypeDef *hcan)
{
	char msg[50];
	sprintf(msg,"Message Transmitted : MB0 \r\n");
	HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
}
void HAL_CAN_TxMailbox1CompleteCallback(CAN_HandleTypeDef *hcan)
{
	char msg[50];
	sprintf(msg,"Message Transmitted : MB1 \r\n");
	HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
}
void HAL_CAN_TxMailbox2CompleteCallback(CAN_HandleTypeDef *hcan)
{
	char msg[50];
	sprintf(msg,"Message Transmitted : MB2 \r\n");
	HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
}

CAN_RxHeaderTypeDef hcanrx;

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
	uint8_t rcv_msg[8];
	char msg[50];


	if(HAL_CAN_GetRxMessage(&hcan1,CAN_RX_FIFO0,&hcanrx,rcv_msg) != HAL_OK)
	{
		Error_handler();
	}

	if(hcanrx.StdId == 0x65D && hcanrx.RTR == 0)
	{
		//data bit sent from n1 to n2
		Manage_Led(rcv_msg[0]);
		sprintf(msg,"Message Received : #%x /r/n",rcv_msg[0]);
	}

	else if (hcanrx.StdId == 0x651 && hcanrx.RTR == 1)
	{
		//Remote frame from n1 to n2
		Send_Response(hcanrx.StdId);
		return;
	}
	else if(hcanrx.StdId == 0x651 && hcanrx.RTR == 0)
	{
		//reply from n2 to n1
		sprintf(msg,"Message Received : #%x /r/n",rcv_msg[0] << 8 | rcv_msg[1]);
	}

	HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
}
void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
	char msg[50];
	sprintf(msg,"ERROR IS THERE BRO \r\n");
	HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
}


uint8_t led_no = 0;
void CAN1_Tx(void)
{
	uint8_t msg[1] ;
	uint32_t TxMailBox;

	CAN_TxHeaderTypeDef hcantx;

	HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);

	hcantx.DLC = 1;
	hcantx.StdId = 0x65D;
	hcantx.IDE = CAN_ID_STD;
	hcantx.RTR = CAN_RTR_DATA;

	msg[0] = ++led_no;
	if(led_no == 4)
	{
		led_no = 0;
	}
	if(HAL_CAN_AddTxMessage(&hcan1,&hcantx,msg,&TxMailBox) != HAL_OK)
	{
		Error_handler();
	}


}

void Manage_Led(uint8_t led)
{
	if(led == 0)
	{
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8,GPIO_PIN_RESET);
	}
	else if(led == 1)
	{
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8,GPIO_PIN_RESET);
	}
	else if(led == 2)
	{
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8,GPIO_PIN_RESET);
	}
	else if(led == 3)
	{
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8,GPIO_PIN_SET);
	}
}
void Send_Response(uint8_t StdId)
{
	uint8_t response[2] = {0xC1,0xAB};
	uint32_t TxMailBox;

	CAN_TxHeaderTypeDef hcantx;

	hcantx.DLC = 2;
	hcantx.StdId = 0x65D;
	hcantx.IDE = CAN_ID_STD;
	hcantx.RTR = CAN_RTR_DATA;

	if(HAL_CAN_AddTxMessage(&hcan1,&hcantx,response,&TxMailBox) != HAL_OK)
	{
		Error_handler();
	}
}
