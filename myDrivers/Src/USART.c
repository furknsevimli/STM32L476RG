/*
 * USART.c
 *
 *  Created on: Sep 9, 2025
 *      Author: furkan
 */

#include "USART.h"

static void CloseUSART_ISR_TX(USART_HandleTypeDef_t *USART_Handle)
{
	USART_Handle->TxBufferSize = 0;
	USART_Handle->TxStatus = USART_BUS_FREE;

	USART_Handle->Instance->CR1 &= ~(0x1U << USART_CR1_TxEIE);

}

static void CloseUSART_ISR_RX(USART_HandleTypeDef_t *USART_Handle)
{
	USART_Handle->RxBufferSize = 0;
	USART_Handle->RxStatus = USART_BUS_FREE;

	USART_Handle->Instance->CR1 &= ~(0x1U << USART_CR1_RxNEIE);

}


static void USART_SendWith_IT(USART_HandleTypeDef_t *USART_Handle){

	if( ( USART_Handle->Init.WordLength == USART_WORDLENGTH_9Bits) && ( USART_Handle->Init.Parity == USART_PARITY_NONE) )
	{
		uint16_t *p16BitsData = (uint16_t*)(USART_Handle->pTxBuffer);

		USART_Handle->Instance->TDR = (uint16_t)(*p16BitsData & (uint16_t)0x01FFU);
		USART_Handle->pTxBuffer += sizeof(uint16_t);
		USART_Handle->TxBufferSize -= 2;

	}
	else
	{
		USART_Handle->Instance->TDR = (uint8_t)(*(USART_Handle->pTxBuffer) & (uint8_t)0x00FF);
		USART_Handle->pTxBuffer++;
		USART_Handle->TxBufferSize -= 2;
	}

	if(	USART_Handle->TxBufferSize == 0 )
	{
		CloseUSART_ISR_TX(USART_Handle);
	}
}


static void USART_ReceiveWith_IT(USART_HandleTypeDef_t *USART_Handle)
{
	uint16_t *p16BitsBuffer;
	uint8_t *p8BitsBuffer;

	if( ( USART_Handle->Init.WordLength == USART_WORDLENGTH_9Bits) && ( USART_Handle->Init.Parity == USART_PARITY_NONE) )
	{
		p16BitsBuffer = (uint16_t*)USART_Handle->pRxBuffer;
		p8BitsBuffer  = NULL;
	}
	else
	{
		p8BitsBuffer  = (uint8_t*)USART_Handle->pRxBuffer;
		p16BitsBuffer = NULL;
	}

	if(p8BitsBuffer == NULL)
	{
		*p16BitsBuffer = (uint16_t)(USART_Handle->Instance->RDR & 0x01FFU);
		USART_Handle->pRxBuffer += sizeof(uint16_t);
		USART_Handle->RxBufferSize -= 2;
	}
	else
	{
		if( ( USART_Handle->Init.WordLength == USART_WORDLENGTH_9Bits ) && ( USART_Handle->Init.Parity != USART_PARITY_NONE ) )
		{
			*p8BitsBuffer = (uint8_t)(USART_Handle->Instance->RDR & 0x00FFU);
			USART_Handle->pRxBuffer += sizeof(uint8_t);
			USART_Handle->RxBufferSize--;
		}
		else if( ( USART_Handle->Init.WordLength == USART_WORDLENGTH_8Bits ) && ( USART_Handle->Init.Parity == USART_PARITY_NONE ) )
		{
			*p8BitsBuffer = (uint8_t)(USART_Handle->Instance->RDR & 0x00FFU);
			USART_Handle->pRxBuffer += sizeof(uint8_t);
			USART_Handle->RxBufferSize--;
		}
		else
		{
			*p8BitsBuffer = (uint8_t)(USART_Handle->Instance->RDR & 0x007FU);
			USART_Handle->pRxBuffer += sizeof(uint8_t);
			USART_Handle->RxBufferSize--;
		}
	}

	if(USART_Handle->RxBufferSize == 0)
	{
		CloseUSART_ISR_RX(USART_Handle);
	}
}



/**
  * @brief USART_Init   = Configures the USART Peripherals
  *
  * @param USART_Handle = User Config Structure
  *
  * @retval Void
  */

void USART_Init(USART_HandleTypeDef_t *USART_Handle)
{
	uint32_t periphClock  = 0;
	uint32_t mantissaPart = 0;
	uint32_t fractionPart = 0;
	uint32_t USART_DIV_Value = 0;
	uint32_t tempValue = 0;

	/*****OverSampling, WordLength, Mode, Parity*****/
	uint32_t tempReg = 0;

	tempReg = USART_Handle->Instance->CR1;

	tempReg |= (USART_Handle->Init.OverSampling) | (USART_Handle->Init.WordLength) | \
			   (USART_Handle->Init.Mode)         | (USART_Handle->Init.Parity);

	USART_Handle->Instance->CR1 = tempReg;

	/****************    StopBits    ****************/

	tempReg = USART_Handle->Instance->CR2;

	tempReg &= ~(0x3U << USART_CR2_STOP);

	tempReg |= (USART_Handle->Init.StopBits);

	USART_Handle->Instance->CR2 = tempReg;

	/**********    HardWareFlowControl    ***********/

	tempReg = USART_Handle->Instance->CR3;

	tempReg |= (USART_Handle->Init.HardWareFlowControl);

	USART_Handle->Instance->CR3 = tempReg;

	/***** BaudRate Configuration *****/

	if(USART_Handle->Instance == USART1 )
	{
		periphClock = RCC_GetPClock2();
	}
	else
	{
		periphClock = RCC_GetPClock1();

	}

	if(USART_Handle->Init.OverSampling == USART_OVERSAMPLE_8)
	{
		USART_DIV_Value = __USART_DIV_Value_8(periphClock, USART_Handle->Init.BaudRate);
		mantissaPart = USART_DIV_Value / 100;
		fractionPart = USART_DIV_Value - (mantissaPart * 100U);

		fractionPart = ( ( fractionPart + 50U) / 100U ) & (0x7U);
	}
	else
	{
		USART_DIV_Value = __USART_DIV_Value_16(periphClock, USART_Handle->Init.BaudRate);
		mantissaPart = USART_DIV_Value / 100U;
		fractionPart = USART_DIV_Value - (mantissaPart * 100U);

		fractionPart = ( ( fractionPart + 50U) / 100U ) & (0xFU);

	}

	tempValue |= (mantissaPart << 4U);
	tempValue |= (fractionPart << 0U);

	USART_Handle->Instance->BRR = tempValue;
}


/**
  * @brief USART_TransmitData = Transmits Data
  *
  * @param USART_Handle = User Config Structure
  *
  * @param pData = Adress of Data to Send
  *
  * @param dataSize = Length of the data in bytes
  *
  * @retval Void
  */
void USART_TransmitData(USART_HandleTypeDef_t *USART_Handle, uint8_t *pData, uint16_t dataSize)
{
	uint16_t *data16Bits;

	if( (USART_Handle->Init.WordLength == USART_WORDLENGTH_9Bits) && (USART_Handle->Init.Parity == USART_PARITY_NONE) )
	{
		data16Bits = (uint16_t*)pData;
	}
	else
	{
		data16Bits = NULL;
	}

	while(dataSize > 0)
	{
		/*   9 Bits Data No Parity is for Else Condition, for other it will be in if case   */
		while( !( USART_GetFlagStatus(USART_Handle, USART_TXE_FLAG) ) );

		if(data16Bits == NULL)
		{
			USART_Handle->Instance->TDR = (uint8_t)(*pData & 0xFFU);
			pData--;
			dataSize--;
		}
		else
		{
			USART_Handle->Instance->TDR =  (uint16_t)(*data16Bits & (0x01FFU) );
			data16Bits++;
			dataSize -= 2;
		}
	}

	while( !( USART_GetFlagStatus(USART_Handle, USART_TC_FLAG) ) );


}


void USART_ReceiveData(USART_HandleTypeDef_t *USART_Handle, uint8_t *pBuffer, uint16_t dataSize)
{
	uint16_t *p16BitsBuffer;
	uint8_t *p8BitsBuffer;

	if( ( USART_Handle->Init.WordLength == USART_WORDLENGTH_9Bits ) && ( USART_Handle->Init.Parity == USART_PARITY_NONE ) )
	{
		p16BitsBuffer = (uint16_t*)pBuffer;
		p8BitsBuffer  = NULL;
	}
	else
	{
		p8BitsBuffer  = (uint8_t*)pBuffer;
		p16BitsBuffer = NULL;
	}

	while( dataSize > 0)
	{
		while( !( USART_GetFlagStatus(USART_Handle, USART_RXNE_FLAG ) ) );

		if(p8BitsBuffer == NULL)
		{
			*p16BitsBuffer = (uint16_t)(USART_Handle->Instance->RDR & 0x1FFU);
			p16BitsBuffer++;
			dataSize -= 2;
		}
		else
		{
			if( ( USART_Handle->Init.WordLength == USART_WORDLENGTH_9Bits ) && ( USART_Handle->Init.Parity != USART_PARITY_NONE ) )
			{
				*p8BitsBuffer = (uint8_t)(USART_Handle->Instance->RDR & 0x00FFU);
				p8BitsBuffer++;
				dataSize--;
			}
			else if( ( USART_Handle->Init.WordLength == USART_WORDLENGTH_8Bits ) && ( USART_Handle->Init.Parity == USART_PARITY_NONE ) )
			{
				*p8BitsBuffer = (uint8_t)(USART_Handle->Instance->RDR & 0x00FFU);
				p8BitsBuffer++;
				dataSize--;
			}
			else
			{
				*p8BitsBuffer = (uint8_t)(USART_Handle->Instance->RDR & 0x007FU);
				p8BitsBuffer++;
				dataSize--;
			}


		}
	}

}


void USART_TransmitData_IT(USART_HandleTypeDef_t *USART_Handle, uint8_t *pData, uint16_t dataSize)
{
	USART_BusState_t USARTBusState = USART_Handle->TxStatus;

	if(USARTBusState != USART_BUS_TX)
	{
		USART_Handle->pTxBuffer = (uint8_t*)pData;
		USART_Handle->TxBufferSize = (uint16_t)dataSize;
		USART_Handle->TxStatus = USART_BUS_TX;
		USART_Handle->TxISR_Function = USART_SendWith_IT ;

		USART_Handle->Instance->CR1 |= ( 0x1U << USART_CR1_TxEIE );
	}

}

void USART_ReceiveData_IT(USART_HandleTypeDef_t *USART_Handle, uint8_t *pBuffer, uint16_t dataSize)
{
	USART_BusState_t USARTBusState = USART_Handle->RxStatus;

	if(USARTBusState != USART_BUS_RX)
	{
		USART_Handle->pRxBuffer = (uint8_t*)pBuffer;
		USART_Handle->RxBufferSize = (uint16_t)dataSize;
		USART_Handle->RxStatus = USART_BUS_RX;
		USART_Handle->RxISR_Function = USART_ReceiveWith_IT;

		USART_Handle->Instance->CR1 |= (0x1U << USART_CR1_RxNEIE);
	}
}




/**
  * @brief USART_PeriphCmd   = Enable or Disable SPI Peripheral
  * @param USART_Handle = User Config Structure
  *
  * @param stateOfUsart = ENABLE or DISABLE
  *
  * @retval Void
  */
void USART_PeriphCmd(USART_HandleTypeDef_t *USART_Handle, FunctionalState_t stateOfUsart)
{
	if(stateOfUsart == ENABLE)
	{
		USART_Handle->Instance->CR1 |= ( 0x1U << USART_CR1_UE );
	}
	else
	{
		USART_Handle->Instance->CR1 &= ~( 0x1U << USART_CR1_UE );
	}
}


/**
  * @brief USART_GetFlagStatus = Return Flag of ISR Register
  *
  * @param USART_Handle = User Config Structure
  *
  * @param flagName = Flag Name of ISR Register
  *
  * @retval USART_FlagStatus
  */

USART_FlagStatus USART_GetFlagStatus(USART_HandleTypeDef_t *USART_Handle, uint16_t flagName)
{
	return( (USART_Handle->Instance->ISR & flagName) ? USART_FLAG_SET : USART_FLAG_RESET );
}


void USART_InterruptHandler(USART_HandleTypeDef_t *USART_Handle)
{
	uint8_t flagValue = 0;
	uint8_t interruptValue = 0;

	flagValue = (uint8_t)( ( USART_Handle->Instance->ISR >> USART_ISR_TXE ) &  0x1U );
	interruptValue = (uint8_t)( ( USART_Handle->Instance->CR1 >> USART_CR1_TxEIE ) &  0x1U );

	if( flagValue && interruptValue )
	{
		USART_Handle->TxISR_Function(USART_Handle);
	}

	flagValue = ( (USART_Handle->Instance->ISR >> USART_ISR_RXNE) & 0x1U );
	interruptValue = (uint8_t)( ( USART_Handle->Instance->CR1 >> USART_CR1_RxNEIE ) &  0x1U );

	if( flagValue && interruptValue )
	{
		USART_Handle->RxISR_Function(USART_Handle);
	}
}










