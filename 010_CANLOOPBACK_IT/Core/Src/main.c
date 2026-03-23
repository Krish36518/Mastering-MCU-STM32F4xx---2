#include "stm32f1xx_hal.h"
#include "main.h"
#include <string.h>
#include <stdio.h>


void SystemClock_Config(uint8_t);

void UART2_Init(void);

void Error_handler(void);

void CAN1_Init(void);

void CAN1_Tx(void);

void CAN1_Rx(void);

void CAN_Filter_Config(void);

UART_HandleTypeDef huart2;
CAN_HandleTypeDef hcan1;


uint8_t clock_freq = SYS_CLOCK_50MHZ;

int main(void)
{

	HAL_Init();

	SystemClock_Config(clock_freq);

	UART2_Init();

	CAN1_Init();

	CAN_Filter_Config();

	if(HAL_CAN_ActivateNotification(&hcan1, CAN_IT_TX_MAILBOX_EMPTY | CAN_IT_RX_FIFO0_MSG_PENDING | CAN_IT_BUSOFF) != HAL_OK)
	{
		Error_handler();
	}

	if(HAL_CAN_Start(&hcan1) != HAL_OK) // to make can controller get back to its normal mode.
	{
		Error_handler();
	}

	CAN1_Tx();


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
void CAN1_Init(void)
{
	hcan1.Instance = CAN1;
	hcan1.Init.Mode = CAN_MODE_LOOPBACK;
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
void CAN1_Tx(void)
{

	uint8_t our_msg[5] = {'H','E','L','L','O'};

	uint32_t TxMailBox;

	CAN_TxHeaderTypeDef hcantx;

	hcantx.DLC = 5;
	hcantx.StdId = 0x65D;
	hcantx.IDE = CAN_ID_STD;
	hcantx.RTR = CAN_RTR_DATA;

	if(HAL_CAN_AddTxMessage(&hcan1,&hcantx,&our_msg,&TxMailBox) != HAL_OK)
	{
		Error_handler();
	}

}

void CAN1_Rx(void)
{
	uint8_t rcv_msg[5];
	char msg[50];

	CAN_RxHeaderTypeDef hcanrx;

	while(! HAL_CAN_GetRxFifoFillLevel(&hcan1,CAN_RX_FIFO0));

	if(HAL_CAN_GetRxMessage(&hcan1,CAN_RX_FIFO0,&hcanrx,rcv_msg) != HAL_OK)
	{
		Error_handler();
	}

	sprintf(msg,"Message received : %s \r\n",rcv_msg);

	HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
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
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
	uint8_t rcv_msg[5];
	char msg[50];

	CAN_RxHeaderTypeDef hcanrx;


	if(HAL_CAN_GetRxMessage(&hcan1,CAN_RX_FIFO0,&hcanrx,rcv_msg) != HAL_OK)
	{
		Error_handler();
	}

	sprintf(msg,"Message received : %s \r\n",rcv_msg);

	HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
}
void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
	char msg[50];
	sprintf(msg,"ERROR IS THERE BRO \r\n");
	HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
}
void Error_handler(void)
{
	while(1);
}
