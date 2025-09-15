#include "stm32L476RG.h"

static void GPIO_LedConfig();
static void GPIO_ButtonConfig();
//static void LockControl();
//static void EXTI_Config();
//static void GPIO_ButtonInterruptConfig();
//static void SPI_Config();
//static void SPI_GPIO_Config();

//SPI_HandleTypeDef_t SPI_Handle;

/*
void EXTI15_10_IRQHandler()
{
	//char msgToSend[] = "TEST!";

	if( EXTI->PR1 & ( 0x1U << 13U))
	{
		EXTI->PR1 |= ( 0x1U << 13U);
		GPIO_ToglePin(GPIOA, GPIO_PIN_5);
		//SPI_TransmitData(&SPI_Handle, (uint8_t*)msgToSend, strlen(msgToSend) );
		//SPI_TransmitData_IT(&SPI_Handle, (uint8_t*)msgToSend, strlen(msgToSend) );
	}
}
*/
/*
void SPI1_IRQHandler()
{
	SPI_InterruptHandler(&SPI_Handle);
}
*/

int main(void)
{
	GPIO_LedConfig();
	GPIO_ButtonConfig();
//	EXTI_Config();
//	GPIO_LockPin(GPIOC, GPIO_PIN_13);
//	LockControl();
//	GPIO_ButtonInterruptConfig();
//	SPI_GPIO_Config();
//	SPI_Config();


	for(;;)
	{
	//	GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_Pin_Reset);

	}
	/*{

	if(GPIO_ReadPin(GPIOC, GPIO_PIN_13) == GPIO_Pin_Reset ){

		GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_Pin_Set);
	}
	else
	{
		GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_Pin_Reset);
	}

	}*/

}


static void GPIO_LedConfig()
{
	GPIO_InitTypeDef_t GPIO_LedStruct = { 0 };

	RCC_GPIOA_CLK_ENABLE(); // Clock is active

	GPIO_LedStruct.pinNumber = GPIO_PIN_5;
	GPIO_LedStruct.Mode      = GPIO_MODE_OUTPUT;
	GPIO_LedStruct.Ospeedr   = GPIO_SPEED_LOW;
	GPIO_LedStruct.Otyper    = GPIO_OTYPE_PP;

	GPIO_Init(GPIOA, &GPIO_LedStruct); // Config

	memset(&GPIO_LedStruct, 0 , sizeof(GPIO_LedStruct) );
}


static void GPIO_ButtonConfig()
{
	GPIO_InitTypeDef_t GPIO_ButtonStruct = { 0 };

	RCC_GPIOC_CLK_ENABLE(); // Clock is active

	GPIO_ButtonStruct.pinNumber = GPIO_PIN_13;
	GPIO_ButtonStruct.Mode      = GPIO_MODE_INPUT;
	GPIO_ButtonStruct.Pupdr     = GPIO_PUPD_PULLDOWN;

	GPIO_Init(GPIOC, &GPIO_ButtonStruct); // Config

	memset(&GPIO_ButtonStruct, 0 , sizeof(GPIO_ButtonStruct) );
}


/*
static void LockControl()
{
	GPIO_InitTypeDef_t GPIO_LockStruct = { 0 };

	RCC_GPIOC_CLK_ENABLE(); // Clock is active

	GPIO_LockStruct.pinNumber = GPIO_PIN_13;
	GPIO_LockStruct.Mode      = GPIO_MODE_OUTPUT;
	GPIO_LockStruct.Pupdr     = GPIO_PUPD_NOPULL;

	GPIO_Init(GPIOC, &GPIO_LockStruct); // Config

	memset(&GPIO_LockStruct, 0 , sizeof(GPIO_LockStruct) );

}
*/

/*
static void EXTI_Config()
{
	RCC_SYSCFG_CLK_ENABLE(); // Clock is active

	EXTI_LineConfig(EXTI_PortSource_GPIOC, EXTI_LineSource_1);
}
*/

/*
static void GPIO_ButtonInterruptConfig()
{
	EXTI_InitTypeDef_t EXTI_InitStruct = { 0 };

	RCC_SYSCFG_CLK_ENABLE(); // Clock is active

	EXTI_LineConfig(EXTI_PortSource_GPIOC, EXTI_LineSource_13);

	EXTI_InitStruct.EXTI_LineCmd     = ENABLE;
	EXTI_InitStruct.EXTI_LineNumber  = EXTI_LineSource_13;
	EXTI_InitStruct.EXTI_Mode    	 = EXTI_Mode_Interrupt;
	EXTI_InitStruct.TriggerSelection = EXTI_Rising;

	EXTI_Init(&EXTI_InitStruct);

	NVIC_EnableInterrupt(EXTI15_10_IRQNumber);

}
*/

/*
static void SPI_Config()
{

	RCC_SPI1_CLK_ENABLE();

	SPI_Handle.Instance = SPI1;

	SPI_Handle.Init.BaudRate    = SPI_BAUDRATE_DIV8;
	SPI_Handle.Init.CPHA        = SPI_CPHA_FIRST;
	SPI_Handle.Init.BusConfig   = SPI_BUS_FULLDUPLEX;
	SPI_Handle.Init.CPOL        = SPI_CPOL_LOW;
	SPI_Handle.Init.DFF_Format  = SPI_DFF_8BITS;
	SPI_Handle.Init.FrameFormat = SPI_FRAMEFORMAT_MSB;
	SPI_Handle.Init.Mode        = SPI_MODE_MASTER;
	SPI_Handle.Init.SSM_Cmd     = SPI_SSM_ENABLE;

	SPI_Init(&SPI_Handle);

	NVIC_EnableInterrupt(SPI1_IRQNumber);

	SPI_PeriphCmd(&SPI_Handle, ENABLE);
}
*/

/*
static void SPI_GPIO_Config()
{
	GPIO_InitTypeDef_t GPIO_InitStructure = { 0 };

	RCC_GPIOB_CLK_ENABLE();

	GPIO_InitStructure.pinNumber = GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5; // PB3 = SCK, PB4 = MISO, PB5 = MOSI
	GPIO_InitStructure.Mode      = GPIO_MODE_AF;
	GPIO_InitStructure.Ospeedr   = GPIO_SPEED_VERY;
	GPIO_InitStructure.Otyper    = GPIO_OTYPE_PP;
	GPIO_InitStructure.Pupdr     = GPIO_PUPD_NOPULL;
	GPIO_InitStructure.Alternate = GPIO_AF5;

	GPIO_Init(GPIOB, &GPIO_InitStructure);

}
*/









