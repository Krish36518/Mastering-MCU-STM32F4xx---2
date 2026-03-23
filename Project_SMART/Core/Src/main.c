#include "stm32f4xx_hal.h"
#include "main.h"
#include <stdio.h>
#include <string.h>

void SystemClock_Config(void);

void Error_handler(void);

void UART2_Init(void);
void UART1_Init(void);
void Empty_Data(void);
void GPIO_Init(void);

void Img_to_char1(void);
void Img_to_char2(void);
void combine_to_template(void);
void store_atpg(void); //checking by storing in page no 1
void uploadtostm(void);
void GPIO_Analog_Init(void);
void Check_Total_Templates(void);
void GPIO_Button_Init(void);
void Search_the_id(void);
void Scan_finger_store(void);
void Scan_finger_search(void);
void check(void);
void Store_Data_for_People(void);

void fetch_details(void);


UART_HandleTypeDef huart2;
UART_HandleTypeDef huart1;

TIM_HandleTypeDef htimer2;

char* msg = "Please place your finger on the sensor \r\n";
char msg1[200];

uint8_t Store_Copy[15];
uint8_t no = 10;
uint8_t finger_count = 1;
uint8_t id_no;

int main(void)
{
	HAL_Init();

	SystemClock_Config();

	UART2_Init();

	UART1_Init();

	GPIO_Button_Init();

	for(uint8_t i = 0; i< 15;i++)
	{
		Store_Copy[i] = Store[i];
	}
	//Empty the whole template data
	//Empty_Data();

	//First we will enroll  fingerprints and store it

	//Store_Data_for_People();


	check();

	Search_the_id();

	fetch_details();

	Search_the_id();

	fetch_details();

	Search_the_id();

	fetch_details();

	Search_the_id();

	fetch_details();


	HAL_Delay(1500);

	while(1);

	return(0);
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
    * in the RCC_OscInitTypeDef structure.
    *
    * HSE = 25 MHz (Blackpill), PLL to 84 MHz SYSCLK
    * VCO = (HSE / M) * N = (25 / 25) * 336 = 336 MHz
    * SYSCLK = VCO / P = 336 / 4 = 84 MHz
    * USB/48 MHz = VCO / Q = 336 / 7 = 48 MHz
    */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE | RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_OFF;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 7;

  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK  |
                                RCC_CLOCKTYPE_SYSCLK|
                                RCC_CLOCKTYPE_PCLK1 |
                                RCC_CLOCKTYPE_PCLK2;

  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;  // 84 MHz
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;         // HCLK  = 84 MHz
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;          // APB1 = 42 MHz
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;          // APB2 = 84 MHz

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_handler();
  }

  /* Optional: make sure SysTick uses HCLK and has proper priority for FreeRTOS */
  HAL_SYSTICK_Config(HAL_RCC_GetHCLKFreq() / 1000);
  HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
  HAL_NVIC_SetPriority(SysTick_IRQn, 15, 0);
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

void UART1_Init(void)
{

	huart1.Instance = USART1;
	huart1.Init.BaudRate = 57600;
	huart1.Init.WordLength = UART_WORDLENGTH_8B;
	huart1.Init.StopBits = UART_STOPBITS_1 ;
	huart1.Init.Parity = UART_PARITY_NONE;
	huart1.Init.Mode = UART_MODE_TX_RX;
	huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
	if((HAL_UART_Init(&huart1)) != HAL_OK)
	{
		Error_handler();
	}
}
void Error_handler()
{
	HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_9);
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{

	HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
}

void GPIO_Init(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();

}

void GPIO_Analog_Init(void)
{
	GPIO_InitTypeDef gpioAnalog;

	uint32_t pins =  GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5 |
			GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 |
			GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_15 ;
	gpioAnalog.Pin = pins;
	gpioAnalog.Mode = GPIO_MODE_ANALOG;

	HAL_GPIO_Init(GPIOA,&gpioAnalog);

	uint32_t pinss =  GPIO_PIN_0 |GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5 |
			GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 |
			GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_15 ;

	gpioAnalog.Pin = pinss;
	HAL_GPIO_Init(GPIOC,&gpioAnalog);
}

void GPIO_Button_Init(void)
{
	GPIO_InitTypeDef buttongpio;
	__HAL_RCC_GPIOC_CLK_ENABLE();

	__HAL_RCC_GPIOA_CLK_SLEEP_DISABLE();
	__HAL_RCC_GPIOC_CLK_SLEEP_DISABLE();

	buttongpio.Pin = GPIO_PIN_0;
	buttongpio.Mode = GPIO_MODE_IT_FALLING;
	buttongpio.Pull = GPIO_PULLUP;

	HAL_GPIO_Init(GPIOA,&buttongpio);

	HAL_NVIC_EnableIRQ(EXTI0_IRQn);
	HAL_NVIC_SetPriority(EXTI0_IRQn,15,0);

}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
	if(HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),HAL_MAX_DELAY) != HAL_OK)
	{
		Error_handler();
	}

}

void Scan_finger_store(void)
{
    uint8_t data[12];

    while(1)
    {
        HAL_UART_Transmit(&huart1,GenImg,sizeof(GenImg),HAL_MAX_DELAY);

        __HAL_UART_CLEAR_OREFLAG(&huart1);
		__HAL_UART_CLEAR_NEFLAG(&huart1);
		__HAL_UART_CLEAR_FEFLAG(&huart1);

        if(HAL_UART_Receive(&huart1, data, 12,2000) == HAL_OK)
        {
            if(data[9] == 0x00)
             {
                 sprintf(msg1,"Finger no %d]] detected\r\n",finger_count);
                 HAL_UART_Transmit(&huart2,(uint8_t*)msg1,strlen(msg1),HAL_MAX_DELAY);
                 break;
             }

             HAL_Delay(500);
        }

    }
}

void Img_to_char1(void)
{
	uint8_t data[12];
	HAL_UART_Transmit(&huart1,Genchar1,sizeof(Genchar1),HAL_MAX_DELAY);
	HAL_UART_Receive(&huart1, data, 12,2000);
	if(data[9] == 0x00)
	{
		msg = " 1st Converted to Character file \r\n";
		HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
	}
}
void Img_to_char2(void)
{
	uint8_t data[12];
	HAL_UART_Transmit(&huart1,Genchar2,sizeof(Genchar2),HAL_MAX_DELAY);
	HAL_UART_Receive(&huart1, data, 12,2000);
	if(data[9] == 0x00)
	{
		msg = " 2 Converted to Character file \r\n";
		HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
	}
}
void combine_to_template(void)
{
	uint8_t data[12];
	HAL_UART_Transmit(&huart1,RegModel,sizeof(RegModel),HAL_MAX_DELAY);
	HAL_UART_Receive(&huart1, data, 12,2000);
	if(data[9] == 0x00)
	{
		msg = " Converted to template succesfully \r\n";
		HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
	}
}
void store_atpg(void)
{

	uint8_t data[12];
	HAL_UART_Transmit(&huart1,Store_Copy,sizeof(Store_Copy),HAL_MAX_DELAY);
	HAL_UART_Receive(&huart1, data, 12,2000);
	if(data[9] == 0x00)
	{
		sprintf(msg1,"The fingerprint template for finger number %d is stored succesfully at page no %02d \r\n",finger_count,Store_Copy[12]);
		HAL_UART_Transmit(&huart2,(uint8_t*)msg1,strlen(msg1),HAL_MAX_DELAY);
	}
	Store_Copy[12] += 1;
	Store_Copy[14] += 1;

	msg = "Succesfully incrimented values at store for next data to be able to store at next page \r\n";
	HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);


}
void uploadtostm(void)
{

	uint8_t data[12];
	uint8_t rcv_buf[556];
	HAL_UART_Transmit(&huart1,UpChar,sizeof(UpChar),HAL_MAX_DELAY);
	HAL_UART_Receive(&huart1, data, 12,2000);
	if(data[9] == 0x00)
	{
		msg = " Initiating upload to STM\r\n";
		HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
		__HAL_UART_CLEAR_OREFLAG(&huart1);


		if(HAL_UART_Receive(&huart1,rcv_buf,556,3000) == HAL_OK)
		{
			msg = "STM Received the data now sending to print it\r\n";
			HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
			msg = "\r\n--- FINGERPRINT HEX DATA ---\r\n";
			HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 1000);
			char hex_str[6]; // Buffer to hold the converted text (e.g., "FF ")

			for (int i = 0; i < 556; i++)
			{
			    // Convert the raw byte into a 2-character Hex string followed by a space
			    sprintf(hex_str, "%02X ", rcv_buf[i]);
			    HAL_UART_Transmit(&huart2, (uint8_t*)hex_str, strlen(hex_str), 10);

			    // Every 16 bytes, print a "New Line" so it formats nicely on your screen
			    if ((i + 1) % 16 == 0)
			    {
			        HAL_UART_Transmit(&huart2, (uint8_t*)"\r\n", 2, 10);
			    }
			}

			msg = "\r\n--- END OF DATA ---\r\n";
			HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 1000);
		}
		else
		{
			msg  = "Data nahi mila mujhe bhai mai kya karu re \r\n";
			HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 1000);
		}

		// NEW CODE: Convert to readable Hex and print neatly



	}
}

void Empty_Data(void)
{
	uint8_t data[12];
	HAL_UART_Transmit(&huart1,Empty,sizeof(Empty),HAL_MAX_DELAY);
	HAL_UART_Receive(&huart1, data, 12,2000);
	if(data[9] == 0x00)
	{
		msg = " All templates in the board are emptied BINGO!!\r\n";
		HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),HAL_MAX_DELAY);
	}
}

void Store_Data_for_People(void)
{
	for(uint8_t j = 0;j < no;j++)
	{
		msg = "Please place your finger on the sensor \r\n";

		if(HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),HAL_MAX_DELAY) != HAL_OK)
		{
			Error_handler();
		}

		Scan_finger_store();

		Img_to_char1();

		HAL_Delay(2500);

		msg = "Please place finger again \r\n";

		if(HAL_UART_Transmit(&huart2,(uint8_t*)msg,strlen(msg),HAL_MAX_DELAY) != HAL_OK)
		{
			Error_handler();
		}

		HAL_Delay(1500);

		Scan_finger_store();

		Img_to_char2();

		combine_to_template();

		store_atpg();

		uploadtostm();

		finger_count++;

		HAL_Delay(4000);
	}

	msg = "Captured the data for given people succesfully";
	HAL_UART_Transmit(&huart2, (uint8_t*)msg,strlen(msg),2000);
}

void Search_the_id(void)
{
	msg = "\r\n--- AUTHENTICATION MODE ---\r\nPlease place your finger to search...\r\n";
	HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 1000);

	// 1. We only need ONE scan to perform a search!
	Scan_finger_search();
	Img_to_char1();

	HAL_Delay(200);

    // The Search response packet is 16 bytes long
	uint8_t data[16] = {0}; // Initialize with zeros to be safe

	msg = "Searching database...\r\n";
	HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 1000);


	// 2. Send the Search command
	HAL_UART_Transmit(&huart1, Search, sizeof(Search), 1000);

    // 3. Receive the full 16-byte packet ALL AT ONCE
	if(HAL_UART_Receive(&huart1, data, 16, 10000) == HAL_OK)
	{
		if(data[9] == 0x00) // 0x00 means a Match was Found!
		{
			msg = "Lets start the match baby!\r\n";
			HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 1000);

			// Extract the ID from byte 10 (High) and byte 11 (Low)
			id_no = (data[10] << 8) | data[11];

            // Print the success message using msg1
			sprintf(msg1, "SUCCESS: The following data found at id no %d\r\n", id_no);
			HAL_UART_Transmit(&huart2, (uint8_t*)msg1, strlen(msg1), 2000);
		}
		else if (data[9] == 0x09)
		{
			// 0x09 means the sensor searched, but this finger isn't enrolled
			msg = "Fingerprint not founf in the database error hai.\r\n";
			HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 2000);
		}
		else
		{
			sprintf(msg1, "Search Error. Sensor Code: 0x%02X\r\n", data[9]);
			HAL_UART_Transmit(&huart2, (uint8_t*)msg1, strlen(msg1), 2000);
		}
	}
	else
	{
		// If the UART times out completely
		msg = "Bhai receive nahi ho rahi id mai kya kru re (UART Timeout!)\r\n";
		HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 2000);

        // Print whatever partial data it DID receive for debugging
        sprintf(msg1, "Raw Data caught: %02X %02X %02X %02X %02X\r\n", data[0], data[1], data[2], data[8], data[9]);
        HAL_UART_Transmit(&huart2, (uint8_t*)msg1, strlen(msg1), 2000);

		Error_handler();
	}
}
void Scan_finger_search(void)
{
    uint8_t data[12];

    while(1)
    {
        HAL_UART_Transmit(&huart1,GenImg,sizeof(GenImg),HAL_MAX_DELAY);

        __HAL_UART_CLEAR_OREFLAG(&huart1);
		__HAL_UART_CLEAR_NEFLAG(&huart1);
		__HAL_UART_CLEAR_FEFLAG(&huart1);

        if(HAL_UART_Receive(&huart1, data, 12,2000) == HAL_OK)
        {
            if(data[9] == 0x00)
             {
                 sprintf(msg1,"Finger  detected\r\n");
                 HAL_UART_Transmit(&huart2,(uint8_t*)msg1,strlen(msg1),HAL_MAX_DELAY);
                 break;
             }

             HAL_Delay(500);
        }

    }
}
void check(void)
{
	Check_Total_Templates();
}
void Check_Total_Templates(void)
{
    uint8_t data[12]; // The response packet is 12 bytes

    msg = "\r\n--- CHECKING DATABASE SIZE ---\r\n";
    HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 1000);

    // 1. Send the command to the sensor
    HAL_UART_Transmit(&huart1, ReadTemplateNum, sizeof(ReadTemplateNum), 1000);
    __HAL_UART_CLEAR_OREFLAG(&huart1);

    // 2. Read the response
    if(HAL_UART_Receive(&huart1, data, 12, 2000) == HAL_OK)
    {
        if(data[9] == 0x00) // 0x00 means Success!
        {
            // The total count is split across byte 10 (High) and byte 11 (Low)
            uint16_t total_stored = (data[10] << 8) | data[11];

            if (total_stored == 0)
            {
                msg = "The database is COMPLETELY EMPTY (0 templates).\r\n";
                HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 1000);
            }
            else
            {
                sprintf(msg1, "SUCCESS: There are %d fingerprints saved in the sensor!\r\n", total_stored);
                HAL_UART_Transmit(&huart2, (uint8_t*)msg1, strlen(msg1), 2000);
            }
        }
        else
        {
            sprintf(msg1, "Error checking templates. Sensor Code: 0x%02X\r\n", data[9]);
            HAL_UART_Transmit(&huart2, (uint8_t*)msg1, strlen(msg1), 2000);
        }
    }
    else
    {
        msg = "UART Timeout while trying to check templates.\r\n";
        HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 1000);
    }
}

void fetch_details(void)
{
	uint16_t index = id_no - 1;
	if(electoral_list[index].has_voted == not_voted)
	{
		electoral_list[index].has_voted = voted;
		sprintf(msg1, "The given person named %s  with id %d can sucessfully cast his vote here",electoral_list[index].name,electoral_list[index].id);
		if(HAL_UART_Transmit(&huart2, (uint8_t*)msg1,strlen(msg1),2000) != HAL_OK)
		{
					Error_handler();
		}
	}
	else
	{
		sprintf(msg1, "The given person named %s  with id %d has sucessfully casted his vote before",electoral_list[index].name,electoral_list[index].id);
		if(HAL_UART_Transmit(&huart2, (uint8_t*)msg1,strlen(msg1),2000) != HAL_OK)
		{
					Error_handler();
		}
	}
}
