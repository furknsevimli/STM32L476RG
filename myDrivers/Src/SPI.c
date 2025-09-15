/*
 * SPI.c
 *
 *  Created on: Sep 7, 2025
 *      Author: furka
 *
 */

#include "SPI.h"



/**
  * @brief SPI_CloseISR_TX = Disables the Interrupt for Transmission
  *
  * @param SPI_Handle = User Config Structure
  *
  * @retval Void
  */

static void SPI_CloseISR_TX(SPI_HandleTypeDef_t *SPI_Handle)
{
	SPI_Handle->Instance->CR2 &= ~( 0x1U << SPI_CR2_TXEIE );
	SPI_Handle->TxDataSize = 0;
	SPI_Handle->pTxDataAddr = NULL;
	SPI_Handle->busStateTx = SPI_BUS_FREE;

}



/**
  * @brief SPI_CloseISR_RX = Disables the Interrupt for Reception
  *
  * @param SPI_Handle = User Config Structure
  *
  * @retval Void
  */

static void SPI_CloseISR_RX(SPI_HandleTypeDef_t *SPI_Handle)
{
	SPI_Handle->Instance->CR2 &= ~( 0x1U << SPI_CR2_RXNEIE );
	SPI_Handle->RxDataSize = 0;
	SPI_Handle->pRxDataAddr = NULL;
	SPI_Handle->busStateRx = SPI_BUS_FREE;

}



/**
  * @brief SPI_TransmitHelper_16Bits = Stores the user data into the DR register for 16 bits format
  *
  * @param SPI_Handle = User Config Structure
  *
  * @retval Void
  */

static void SPI_TransmitHelper_16Bits(SPI_HandleTypeDef_t *SPI_Handle)
{
	SPI_Handle->Instance->DR = *( (uint16_t*)(SPI_Handle->pTxDataAddr) );

	SPI_Handle->pTxDataAddr += sizeof(uint16_t);
	SPI_Handle->TxDataSize  -= 2;

	if(SPI_Handle->TxDataSize == 0)
	{
		SPI_CloseISR_TX(SPI_Handle);
	}
}



/**
  * @brief SPI_TransmitHelper_8Bits = Stores the user data into the DR register for 8 bits format
  *
  * @param SPI_Handle = User Config Structure
  *
  * @retval Void
  */

static void SPI_TransmitHelper_8Bits(SPI_HandleTypeDef_t *SPI_Handle)
{
	SPI_Handle->Instance->DR = *( (uint8_t*)(SPI_Handle->pTxDataAddr) );

	SPI_Handle->pTxDataAddr += sizeof(uint8_t);
	SPI_Handle->TxDataSize--;

	if(SPI_Handle->TxDataSize == 0)
	{
		SPI_CloseISR_TX(SPI_Handle);
	}
}



/**
  * @brief SPI_ReceiveHelper_16Bits = Reads the data registers and store into the user variable for 16 bits format
  *
  * @param SPI_Handle = User Config Structure
  *
  * @retval Void
  */

static void SPI_ReceiveHelper_16Bits(SPI_HandleTypeDef_t *SPI_Handle)
{
	*( (uint8_t*)SPI_Handle->pRxDataAddr ) = *( (__IO uint8_t*)(&SPI_Handle->Instance->DR));

	SPI_Handle->pRxDataAddr += sizeof(uint8_t);
	SPI_Handle->RxDataSize--;

	if(SPI_Handle->RxDataSize == 0)
	{
		SPI_CloseISR_RX(SPI_Handle);
	}
}



/**
  * @brief SPI_ReceiveHelper_8Bits = Reads the data registers and store into the user variable for 8 bits format
  *
  * @param SPI_Handle = User Config Structure
  *
  * @retval Void
  */

static void SPI_ReceiveHelper_8Bits(SPI_HandleTypeDef_t *SPI_Handle)
{
	*( (uint16_t*)SPI_Handle->pRxDataAddr ) = *( (__IO uint16_t*)(&SPI_Handle->Instance->DR));

	SPI_Handle->pRxDataAddr += sizeof(uint16_t);
	SPI_Handle->RxDataSize -= 2 ;

	if(SPI_Handle->RxDataSize == 0)
	{
		SPI_CloseISR_RX(SPI_Handle);
	}
}



/**
  * @brief SPI_Init   = Configures the SPI Peripherals
  *
  * @param SPI_Handle = User Config Structure
  *
  * @retval Void
  */

void SPI_Init(SPI_HandleTypeDef_t *SPI_Handle)
{
	uint32_t tempValue;

	tempValue = SPI_Handle->Instance->CR1;

	tempValue |= (SPI_Handle->Init.BaudRate)   | (SPI_Handle->Init.CPHA) | (SPI_Handle->Init.CPOL) 			|  \
		         (SPI_Handle->Init.DFF_Format) | (SPI_Handle->Init.Mode) | (SPI_Handle->Init.FrameFormat)   |  \
				 (SPI_Handle->Init.BusConfig)  | (SPI_Handle->Init.SSM_Cmd);

	SPI_Handle->Instance->CR1 |= tempValue;

}



/**
  * @brief SPI_PeriphCmd   = Enable or Disable SPI Peripheral
  * @param SPI_Handle = User Config Structure
  *
  * @param stateOfSPI = ENABLE or DISABLE
  *
  * @retval Void
  */

void SPI_PeriphCmd(SPI_HandleTypeDef_t *SPI_Handle, FunctionalState_t stateOfSPI)
{
		if(stateOfSPI == ENABLE)
		{
			SPI_Handle->Instance->CR1 |= (0x1U << SPI_CR1_SPE);
		}
		else
		{
			SPI_Handle->Instance->CR1 &= ~(0x1U << SPI_CR1_SPE);

		}
}



/**
  * @brief SPI_TransmitData = Transmits Data to the Slave
  *
  * @param SPI_Handle = User Config Structure
  *
  * @param pData = Adress of Data to Send
  *
  * @param sizeOfData = Length of the data in bytes
  *
  * @retval Void
  */

void SPI_TransmitData(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pData, uint16_t sizeOfData)
{
	if(SPI_Handle->Init.DFF_Format == SPI_DFF_16BITS)
	{
		while(sizeOfData > 0)
		{
			if( SPI_GetFlagStatus(SPI_Handle, SPI_TXE_FLAG) )
			{
				SPI_Handle->Instance->DR = *( (uint16_t*)pData );
				pData += sizeof(uint16_t);
				sizeOfData -= 2;

			}
		}
	}
 	else
	{
		while(sizeOfData > 0)
		{
			if( SPI_GetFlagStatus(SPI_Handle, SPI_TXE_FLAG) )
			{
				SPI_Handle->Instance->DR = *pData;
				pData++;
				sizeOfData--;

			}
		}

	}

	while( SPI_GetFlagStatus(SPI_Handle, SPI_BUSY_FLAG) );

}



/**
  * @brief SPI_TransmitData_IT = Sends the data to external world with Interrupt method
  *
  * @param SPI_Handle = User Config Structure
  *
  * @param pData = Adress of Data to Send
  *
  * @param sizeOfData = Length of the data in bytes
  *
  * @retval Void
  */

void SPI_TransmitData_IT(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pData, uint16_t sizeOfData)
{
	SPI_BusStatus_t busState = SPI_Handle->busStateTx;

	if(busState != SPI_BUS_BUSY_TX)
	{
		SPI_Handle->pTxDataAddr = (uint8_t*)pData;
		SPI_Handle->TxDataSize  = (uint16_t)sizeOfData;
		SPI_Handle->busStateTx  = SPI_BUS_BUSY_TX;

		if(SPI_Handle->Instance->CR1 & (0x1U << SPI_CR1_DFF ) )
		{
			SPI_Handle->TxISRFunction = SPI_TransmitHelper_16Bits;
		}
		else
		{
			SPI_Handle->TxISRFunction = SPI_TransmitHelper_8Bits;

		}
		SPI_Handle->Instance->CR2 |= ( 0x1U << SPI_CR2_TXEIE );
	}
}



void SPI_InterruptHandler(SPI_HandleTypeDef_t *SPI_Handle)
{
	uint8_t InterruptSource = 0;
	uint8_t InterruptFlag   = 0;

	InterruptSource = ( SPI_Handle->Instance->CR2 & (0x1U << SPI_CR2_TXEIE ) );
	InterruptFlag   = ( SPI_Handle->Instance->SR  & (0x1U << SPI_SR_TXE ) );

	if( (InterruptSource != 0) && (InterruptFlag!=0) )
	{
		SPI_Handle->TxISRFunction(SPI_Handle);
	}


	InterruptSource = ( SPI_Handle->Instance->CR2 & (0x1U << SPI_CR2_RXNEIE ) );
	InterruptFlag   = ( SPI_Handle->Instance->SR  & (0x1U << SPI_SR_RXNE ) );

	if( (InterruptSource != 0) && (InterruptFlag!=0) )
	{
		SPI_Handle->RxISRFunction(SPI_Handle);
	}

}



/**
  * @brief SPI_ReceiveData = Receive Data from the Slave
  *
  * @param SPI_Handle = User Config Structure
  *
  * @param pData = Adress of Data to Store the Values
  *
  * @param sizeOfData = Length of the data in bytes
  *
  * @retval Void
  */

void SPI_ReceiveData(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pBuffer, uint16_t sizeOfData)
{
	if(SPI_Handle->Init.DFF_Format == SPI_DFF_16BITS)
	{
		while(sizeOfData > 0)
		{
			if(SPI_GetFlagStatus(SPI_Handle, SPI_RXNE_FLAG))
			{
				*( (uint16_t*)pBuffer ) = (uint16_t)SPI_Handle->Instance->DR;
				pBuffer += sizeof(uint16_t);
				sizeOfData -= 2;
			}
		}
	}
	else
	{
		while(sizeOfData > 0)
		{
			if(SPI_GetFlagStatus(SPI_Handle, SPI_RXNE_FLAG))
			{
				*(pBuffer) = *( (__IO uint8_t*)&SPI_Handle->Instance->DR );
				pBuffer += sizeof(uint8_t);
				sizeOfData--;
			}
		}
	}
}



/**
  * @brief SPI_ReceiveData_IT = Reads the data from external world with Interrupt method
  *
  * @param SPI_Handle = User Config Structure
  *
  * @param pBuffer = Stores the data in this variable
  *
  * @param sizeOfData = Length of the data in bytes
  *
  * @retval Void
  */

void SPI_ReceiveData_IT(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pBuffer, uint16_t sizeOfData)
{
	SPI_BusStatus_t busState = SPI_Handle->busStateRx;

	if(busState != SPI_BUS_BUSY_RX)
	{
		SPI_Handle->pRxDataAddr = (uint8_t*)pBuffer;
		SPI_Handle->RxDataSize  = (uint16_t)sizeOfData;
		SPI_Handle->busStateRx  = SPI_BUS_BUSY_RX;

		if(SPI_Handle->Instance->CR1 & (0x1U << SPI_CR1_DFF) )
		{
			SPI_Handle->RxISRFunction = SPI_ReceiveHelper_16Bits;
		}
		else
		{
			SPI_Handle->RxISRFunction = SPI_ReceiveHelper_8Bits;
		}

		SPI_Handle->Instance->CR2 |= (0x1U << SPI_CR2_RXNEIE);
	}
}



/**
  * @brief SPI_GetFlagStatus = Return Flag of SR Register
  * @param SPI_Handle = User Config Structure
  *
  * @param SPI_Flag = Flag Name of SR Register
  *
  * @retval SPI_FlagStatus
  */

SPI_FlagStatus SPI_GetFlagStatus(SPI_HandleTypeDef_t *SPI_Handle, uint16_t SPI_Flag)
{
	return(SPI_Handle->Instance->SR & SPI_Flag) ? SPI_FLAG_SET : SPI_FLAG_RESET;

}











