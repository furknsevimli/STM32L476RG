/*
 * USART.c
 *
 *  Created on: Sep 11, 2025
 *      Author: furkan
 */

#include "stm32L476RG.h"

USART_HandleTypeDef_t USART_Handle;

static void GPIO_Config(void);
static void USART_Config(void);


void USART2_IRQHandler()
{
	USART_InterruptHandler(&USART_Handle);


}

int main(void)
{
	//char msgToSend[] = "Hello World!\n";
	char msgToSend[] = "This is a test message!\n";
	char receivedData[30];

	GPIO_Config();
	USART_Config();

//	USART_TransmitData(&USART_Handle, (uint8_t*)msgToSend, strlen(msgToSend) );
//	USART_ReceiveData(&USART_Handle, (uint8_t*)msgToSend, strlen(msgToSend) ); //strlen(msgToSend) yerine data boyutu
	USART_TransmitData_IT(&USART_Handle, (uint8_t*)msgToSend, strlen(msgToSend));
	USART_ReceiveData_IT(&USART_Handle, (uint8_t*)receivedData, 20 ); // 20 byte veride bir interrupt

	while(1);


}

static void USART_Config(void)
{
	RCC_USART2_CLK_ENABLE();

	USART_Handle.Instance = USART2;

	USART_Handle.Init.BaudRate = 4800;
	USART_Handle.Init.HardWareFlowControl = USART_HW_NONE;
	USART_Handle.Init.Mode = USART_MODE_Tx_Rx;
	USART_Handle.Init.OverSampling = USART_OVERSAMPLE_16;
	USART_Handle.Init.StopBits = USART_STOPBITS_1;
	USART_Handle.Init.Parity = USART_PARITY_NONE;
	USART_Handle.Init.WordLength = USART_WORDLENGTH_8Bits;

	USART_Init(&USART_Handle);

	NVIC_EnableInterrupt(USART2_IRQNumber);


	USART_PeriphCmd(&USART_Handle, ENABLE);

}


static void GPIO_Config()
{
	RCC_GPIOD_CLK_ENABLE();

	GPIO_InitTypeDef_t GPIO_InitStructure = { 0 };

	GPIO_InitStructure.pinNumber = GPIO_PIN_5;
	GPIO_InitStructure.Mode      = GPIO_MODE_AF;
	GPIO_InitStructure.Otyper    = GPIO_OTYPE_PP;
	GPIO_InitStructure.Ospeedr   = GPIO_SPEED_HIGH;
	GPIO_InitStructure.Pupdr     = GPIO_PUPD_NOPULL;
	GPIO_InitStructure.Alternate = GPIO_AF7;

	GPIO_Init(GPIOD, &GPIO_InitStructure);

}









