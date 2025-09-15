/*
 * GPIO.c
 *
 *  Created on: Aug 8, 2025
 *      Author: furkan
 */

#include "GPIO.h"


/**
  * @brief GPIO_Init = Configures the Port and Pin
  * @param GPIOx = GPIO Port Base Address
  *
  * @param GPIO_ConfigStruct = User Config Structures
  *
  * @retval Void
  */
void GPIO_Init(GPIO_TypeDef_t *GPIOx, GPIO_InitTypeDef_t *GPIO_ConfigStruct)
{
	uint32_t position;
	uint32_t fakePosition = 0;
	uint32_t lastPosition = 0;

	for(position = 0; position < 16; position++)
	{
		fakePosition = ( 0x1 << position );
		lastPosition = (uint32_t)(GPIO_ConfigStruct->pinNumber) & fakePosition;

		if(fakePosition == lastPosition)
		{
			/* MODE CONFIG */
			uint32_t tempValue = GPIOx->MODER;
			tempValue &= ~(0x3U << ( position * 2 ));
			tempValue |= (GPIO_ConfigStruct->Mode << ( position * 2 ) );
			GPIOx->MODER = tempValue;

			if(GPIO_ConfigStruct->Mode == GPIO_MODE_OUTPUT || GPIO_ConfigStruct->Mode == GPIO_MODE_AF )
			{
				/* Output Type CONFIG */
				tempValue  = GPIOx->OTYPER;
				tempValue &= ~(0x1U << position);
				tempValue |= (GPIO_ConfigStruct->Otyper << position);
				GPIOx->OTYPER = tempValue;

				/* Output Speed CONFIG */
				tempValue  = GPIOx->OSPEEDR;
				tempValue &= ~(0x3U << (position * 2 ));
				tempValue |= (GPIO_ConfigStruct->Ospeedr << (position * 2));
				GPIOx->OSPEEDR = tempValue;

			}

			/* Push Pull CONFIG */
			tempValue  = GPIOx->PUPDR;
			tempValue &= (0x3U << (position * 2) );
			tempValue |= (GPIO_ConfigStruct->Pupdr << ( position * 2 ) );
			GPIOx->PUPDR = tempValue;

			if(GPIO_ConfigStruct->Mode == GPIO_MODE_AF)
			{
				tempValue  = GPIOx->AFR[position >> 3U];
				tempValue &= ~(0xFU << ( (position & 0x7U) * 4 ) );
				tempValue |= (GPIO_ConfigStruct->Alternate << ( (position & 0x7U) * 4 ) );
				GPIOx->AFR[position >> 3U]  = tempValue;
			}
		}

	}
}


/**
  * @brief GPIO_WritePin = Makes Pin High or Low
  * @param GPIOx = GPIO Port Base Address
  *
  * @param pinNumber = GPIO Pin Number 0 - 15
  *
  * @param pinState  = GPIO_Pin_Set or GPIO_Pin_Reset
  *
  * @retval Void
  */
void GPIO_WritePin(GPIO_TypeDef_t *GPIOx, uint32_t pinNumber, GPIO_PinState_t pinState)
{
	if( pinState == GPIO_Pin_Set )
	{
		GPIOx->BSRR = pinNumber;
	}
	else
	{
		GPIOx->BSRR = (pinNumber << 16U);
	}

}


/**
  * @brief GPIO_ReadPin = Reads the Pin Of GPIOx
  * @param GPIOx = GPIO Port Base Address
  *
  * @param pinNumber = GPIO Pin Number 0 - 15
  *
  * @retval GPIO_PinState_t
  */
GPIO_PinState_t GPIO_ReadPin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber)
{
	GPIO_PinState_t bitStatus = GPIO_Pin_Reset;

	if( (GPIOx->IDR & pinNumber) != GPIO_Pin_Reset )
	{
		bitStatus = GPIO_Pin_Set;
	}

	return bitStatus;

}


/**
  * @brief GPIO_LockPin = Locks the Pin Of GPIOx
  * @param GPIOx = GPIO Port Base Address
  *
  * @param pinNumber = GPIO Pin Number 0 - 15
  *
  * @retval void
  */
void GPIO_LockPin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber)
{
	uint32_t tempValue = (0x1U << 16U) | pinNumber;
	GPIOx->LCKR = tempValue; // LCKR[16] = '1'  LCKR[15:0] = DATA
	GPIOx->LCKR = pinNumber; // LCKR[16] = '0'  LCKR[15:0] = DATA
	GPIOx->LCKR = tempValue; // LCKR[16] = '1'  LCKR[15:0] = DATA
	tempValue = GPIOx->LCKR;  // Read Lock Register
}



/**
  * @brief GPIO_ToglePin = Toggles the Pin Of GPIOx
  * @param GPIOx = GPIO Port Base Address
  *
  * @param pinNumber = GPIO Pin Number 0 - 15
  *
  * @retval void
  */
void GPIO_ToglePin(GPIO_TypeDef_t *GPIOx, uint16_t pinNumber){

	uint32_t tempODRRegister = GPIOx->ODR;

	GPIOx->BSRR = ( (tempODRRegister & pinNumber ) << 16U ) | ( ~tempODRRegister & pinNumber);

}






























