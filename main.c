/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
#define OLED_ADDR 0x78

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

TIM_HandleTypeDef htim1;

/* USER CODE BEGIN PV */
//letter
const unsigned char A[5] = {0x7E,0x11,0x11,0x11,0x7E};
const unsigned char B[5] = {0x7F,0x49,0x49,0x49,0x36};
const unsigned char C[5] = {0x3E,0x41,0x41,0x41,0x22};
const unsigned char D[5] = {0x7F,0x41,0x41,0x22,0x1C};
const unsigned char E[5] = {0x7F,0x49,0x49,0x49,0x41};
const unsigned char F[5] = {0x7F,0x09,0x09,0x09,0x01};
const unsigned char G[5] = {0x3E,0x41,0x49,0x49,0x7A};
const unsigned char H[5] = {0x7F,0x08,0x08,0x08,0x7F};
const unsigned char I[5] = {0x00,0x41,0x7F,0x41,0x00};
const unsigned char J[5] = {0x20,0x40,0x41,0x3F,0x01};
const unsigned char K[5] = {0x7F,0x08,0x14,0x22,0x41};
const unsigned char L[5] = {0x7F,0x40,0x40,0x40,0x40};
const unsigned char M[5] = {0x7F,0x02,0x0C,0x02,0x7F};
const unsigned char N[5] = {0x7F,0x04,0x08,0x10,0x7F};
const unsigned char O[5] = {0x3E,0x41,0x41,0x41,0x3E};
const unsigned char P[5] = {0x7F,0x09,0x09,0x09,0x06};
const unsigned char Q[5] = {0x3E,0x41,0x51,0x21,0x5E};
const unsigned char R[5] = {0x7F,0x09,0x19,0x29,0x46};
const unsigned char S[5] = {0x46,0x49,0x49,0x49,0x31};
const unsigned char T[5] = {0x01,0x01,0x7F,0x01,0x01};
const unsigned char U[5] = {0x3F,0x40,0x40,0x40,0x3F};
const unsigned char V[5] = {0x1F,0x20,0x40,0x20,0x1F};
const unsigned char W[5] = {0x7F,0x20,0x18,0x20,0x7F};
const unsigned char X[5] = {0x63,0x14,0x08,0x14,0x63};
const unsigned char Y[5] = {0x07,0x08,0x70,0x08,0x07};
const unsigned char Z[5] = {0x61,0x51,0x49,0x45,0x43};
//special char
const unsigned char EX[5] = {0x00,0x00,0x5F,0x00,0x00};
const unsigned char DOT[5]   = {0x00, 0x60, 0x60, 0x00, 0x00};
const unsigned char COMMA[5] = {0x00, 0x80, 0x60, 0x00, 0x00};
const unsigned char QUES[5]  = {0x02, 0x01, 0x51, 0x09, 0x06};
const unsigned char SLASH[5] = {0x20, 0x10, 0x08, 0x04, 0x02};
const unsigned char COLON[5] = {0x00, 0x36, 0x36, 0x00, 0x00};
const unsigned char PERCENT[5] = {0x62,0x64,0x08,0x13,0x23};
//numbers
const unsigned char ZERO[5]  = {0x3E,0x51,0x49,0x45,0x3E};
const unsigned char ONE[5]   = {0x00,0x42,0x7F,0x40,0x00};
const unsigned char TWO[5]   = {0x42,0x61,0x51,0x49,0x46};
const unsigned char THREE[5] = {0x21,0x41,0x45,0x4B,0x31};
const unsigned char FOUR[5]  = {0x18,0x14,0x12,0x7F,0x10};
const unsigned char FIVE[5]  = {0x27,0x45,0x45,0x45,0x39};
const unsigned char SIX[5]   = {0x3C,0x4A,0x49,0x49,0x30};
const unsigned char SEVEN[5] = {0x01,0x71,0x09,0x05,0x03};
const unsigned char EIGHT[5] = {0x36,0x49,0x49,0x49,0x36};
const unsigned char NINE[5]  = {0x06,0x49,0x49,0x29,0x1E};

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM1_Init(void);
static void MX_I2C1_Init(void);

//oled function
void oled_init(void);
void oled_command(unsigned char cmd);
void oled_data(unsigned char data);
void oled_setCursor(uint8_t page,uint8_t column);
void oled_clear(void);
void printChar(const unsigned char *ch);
void printNumber(uint8_t num);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
//  oled_init();
//  oled_clear();
//  oled_setCursor(0,0);
//  for(int i=0;i<128;i++) //this will create a blank line on first display
//  {
//	  oled_data(0xFF);
//  }
//  oled_setCursor(0,0);
//  printChar(S);
//  printChar(W);
//  printChar(A);
//  printChar(T);
//  printChar(H);
//  printChar(I);


  HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);

  oled_init();
  oled_clear();
  int duty[5]={20,40,60,80,99};
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

    /* USER CODE BEGIN 3 */

	  	  for(int i=0;i<5;i++)
	  	  {
	  	      __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, duty[i]);

	  	      oled_setCursor(10,5);

	  	      printChar(D);
	  	      printChar(U);
	  	      printChar(T);
	  	      printChar(Y);
	  	      printChar(COLON);

	  	      printNumber(duty[i]/10);
	  	      printNumber(duty[i]%10);

	  	      printChar(PERCENT);

	  	      HAL_Delay(500);
	  	  }

  }
}

  /* USER CODE END 3 */


/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 400000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 168-1;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 100-1;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/////////////////// OLED FUNCTION/////////////////////////
//oled command function
void oled_command(uint8_t val)
{
	uint8_t arr[2]={0x00,val};//0x00->this is command indicating
	HAL_I2C_Master_Transmit(&hi2c1,OLED_ADDR,arr,2,100);
}
//oled data function
void oled_data(uint8_t val)
{
	uint8_t arr[2]={0x40,val};//0x40->this is data indicating
	HAL_I2C_Master_Transmit(&hi2c1,OLED_ADDR,arr,2,100);
}

//oled initialization
void oled_init(void)
{
    HAL_Delay(100);

    oled_command(0xAE); // Display Off command
    oled_command(0xD5); oled_command(0x80);//0xD5->set display clock setting, 0x80->frequency setting
    oled_command(0xA8); oled_command(0x3F);//0xA8->multiplex ratio command, 0x3F->0x3F=63 in decimal means 64 rows
    oled_command(0xD3); oled_command(0x00);//0xD3->Set vertical display offset, 0x00->No offset
    oled_command(0x40);//Start line = 0
    oled_command(0xAD); oled_command(0x8B); // SH1106 charge pump
    oled_command(0xA1);
    oled_command(0xC8);
    oled_command(0xDA); oled_command(0x12);
    oled_command(0x81); oled_command(0x80);
    oled_command(0xD9); oled_command(0xF1);
    oled_command(0xDB); oled_command(0x40);
    oled_command(0xA4);
    oled_command(0xA6);
    oled_command(0xAF); // ON
}

//oled set cursor
void oled_setCursor(uint8_t page,uint8_t column)
{
	oled_command(0xB0+page);//which page
	oled_command(0x00 + (column&0x0F));// col lower bit
	oled_command(0x10 + (column>>4));//col upper bit
}


//oled clear function
void oled_clear()
{
	uint8_t page,column;
	for(page=0;page<8;page++)//totally 7 page
	{
		oled_setCursor(page,0);
				for(column=0;column<128;column++)//totally 128 column
				{
					oled_data(0x00);
				}
	}

}

//to print the letter
void printChar(const unsigned char *ch)
{
    for(int i=0;i<5;i++)
    {
        oled_data(ch[i]);
    }

    oled_data(0x00); // space between letters
}

void printNumber(uint8_t num)
{
	switch(num)
	{
	case 0:printChar(ZERO);
	    break;
	case 1:printChar(ONE);
		break;
	case 2:printChar(TWO);
		break;
	case 3:printChar(THREE);
		break;
	case 4:printChar(FOUR);
		break;
	case 5:printChar(FIVE);
		break;
	case 6:printChar(SIX);
		break;
	case 7:printChar(SEVEN);
		break;
	case 8:printChar(EIGHT);
		break;
	case 9:printChar(NINE);
		break;
	}

}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
