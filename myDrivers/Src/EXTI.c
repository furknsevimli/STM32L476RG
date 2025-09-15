/*
 * EXTI.c
 *
 *  Created on: Sep 4, 2025
 *      Author: furkan
 */

#include "EXTI.h"


/**
  * @brief EXTI_Init = EXTI Init for valid GPIO port and Line Number
  * @param EXTI_InitStruct = User config structure
  *
  * @retval Void
  */
void EXTI_Init(EXTI_InitTypeDef_t *EXTI_InitStruct)
{
	uint32_t tempValue = 0;

	tempValue = (uint32_t)EXTI_BASE_ADDR;

	EXTI->IMR1 &= ~(0x1U << EXTI_InitStruct->EXTI_LineNumber);
	EXTI->EMR1 &= ~(0x1U << EXTI_InitStruct->EXTI_LineNumber);

	if(EXTI_InitStruct->EXTI_LineCmd != DISABLE)
	{
		tempValue += EXTI_InitStruct->EXTI_Mode;

		*( (__IO uint32_t*)tempValue ) |= (0x1U << EXTI_InitStruct->EXTI_LineNumber);

		tempValue = (uint32_t)EXTI_BASE_ADDR;

		EXTI->RTSR1 &= ~(0x1U << EXTI_InitStruct->EXTI_LineNumber);
		EXTI->FTSR1 &= ~(0x1U << EXTI_InitStruct->EXTI_LineNumber);

		if(EXTI_InitStruct->TriggerSelection == EXTI_Trigger_RF )
		{
			EXTI->RTSR1 |= (0x1U << EXTI_InitStruct->EXTI_LineNumber);
			EXTI->FTSR1 |= (0x1U << EXTI_InitStruct->EXTI_LineNumber);
		}
		else
		{
			tempValue += EXTI_InitStruct->TriggerSelection;
			*( (__IO uint32_t*)tempValue ) |= (0x1U << EXTI_InitStruct->EXTI_LineNumber);

		}
	}
	else
	{
		tempValue = (uint32_t)EXTI_BASE_ADDR;
		tempValue += EXTI_InitStruct->EXTI_Mode;
		*( (__IO uint32_t*)tempValue ) &= ~(0x1U << EXTI_InitStruct->EXTI_LineNumber);

	}

}


/**
  * @brief EXTI_LineConfig = Configures the port and pin for SYSCFG
  * @param portSource = Port value A-I @def_group PORT_Values
  *
  * @param EXTI_LineSource = Pin numbers & Line numbers @def_group EXTI_Line_Values
  *
  * @retval Void
  */
void EXTI_LineConfig(uint8_t portSource, uint8_t EXTI_LineSource)
{
	uint32_t tempValue;

	tempValue  = SYSCFG->EXTICR[EXTI_LineSource >> 2U];
	tempValue &= ~( 0xFU << ( (EXTI_LineSource & 0x3U) * 4) );
	tempValue  = ( portSource << ( (EXTI_LineSource & 0x3U) * 4) );
	SYSCFG->EXTICR[EXTI_LineSource >> 2U] = tempValue;

}


/**
  * @brief NVIC_EnableInterrupt
  * @param IRQNumber = IRQ Number of Line
  *
  * @retval Void
  */
void NVIC_EnableInterrupt(IRQNumber_TypeDef_t IRQNumber)
{
	uint32_t tempValue = 0;

	tempValue  =  ( (IRQNumber >> 5U) + NVIC_ISER0 );
	tempValue &= ~( 0x1U << (IRQNumber & 0x1FU) );
	tempValue |=  ( 0x1U << (IRQNumber & 0x1FU) );
	*( (IRQNumber >> 5U) + NVIC_ISER0 ) = tempValue;


}







