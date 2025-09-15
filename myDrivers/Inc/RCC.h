/*
 * RCC.h
 *
 *  Created on: Aug 7, 2025
 *      Author: furkan
 */
#include "stm32L476RG.h"

#ifndef INC_RCC_H_
#define INC_RCC_H_



/*
 * RCC AHB2 Peripherals Clock Control Macro Definitions
 *
 */

#define RCC_GPIOA_CLK_ENABLE()				do{ uint32_t tempValue = 0;										\
												SET_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOAEN);					\
												tempValue = READ_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOAEN);		\
												UNUSED(tempValue);											\
												}while(0)
#define RCC_GPIOB_CLK_ENABLE()				do{ uint32_t tempValue = 0;										\
												SET_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOBEN);					\
												tempValue = READ_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOBEN);		\
												UNUSED(tempValue);											\
												}while(0)
#define RCC_GPIOC_CLK_ENABLE()				do{ uint32_t tempValue = 0;										\
												SET_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOCEN);					\
												tempValue = READ_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOCEN);		\
												UNUSED(tempValue);											\
												}while(0)
#define RCC_GPIOD_CLK_ENABLE()				do{ uint32_t tempValue = 0;										\
												SET_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIODEN);					\
												tempValue = READ_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIODEN);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_GPIOE_CLK_ENABLE()				do{ uint32_t tempValue = 0;										\
												SET_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOEEN);					\
												tempValue = READ_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOEEN);		\
												UNUSED(tempValue);											\
												}while(0)
#define RCC_GPIOF_CLK_ENABLE()				do{ uint32_t tempValue = 0;										\
												SET_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOFEN);					\
												tempValue = READ_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOFEN);		\
												UNUSED(tempValue);											\
												}while(0)
#define RCC_GPIOG_CLK_ENABLE()				do{ uint32_t tempValue = 0;										\
												SET_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOGEN);					\
												tempValue = READ_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOGEN);		\
												UNUSED(tempValue);											\
												}while(0)
#define RCC_GPIOH_CLK_ENABLE()				do{ uint32_t tempValue = 0;										\
												SET_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOHEN);					\
												tempValue = READ_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOHEN);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_GPIOA_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOAEN)
#define RCC_GPIOB_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOBEN)
#define RCC_GPIOC_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOCEN)
#define RCC_GPIOD_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIODEN)
#define RCC_GPIOE_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOEEN)
#define RCC_GPIOF_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOFEN)
#define RCC_GPIOG_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOGEN)
#define RCC_GPIOH_CLK_DISABLE()				CLEAR_BIT(RCC->AHB2ENR,RCC_AHB2ENR_GPIOHEN)


/*
 * RCC APB2 Peripherals Clock Control Macro Definitions
 *
 */

#define RCC_SPI1_CLK_ENABLE()				do{	uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB2ENR,RCC_APB2ENR_SPI1);						\
												tempValue = READ_BIT(RCC->APB2ENR,RCC_APB2ENR_SPI1);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_SPI1_CLK_DISABLE()				CLEAR_BIT(RCC->APB2ENR,RCC_APB2ENR_SPI1)

#define RCC_SYSCFG_CLK_ENABLE()				do{ uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB2ENR,RCC_APB2ENR_SYSCFGEN);					\
												tempValue = READ_BIT(RCC->APB2ENR,RCC_APB2ENR_SYSCFGEN);    \
												UNUSED(tempValue);											\
												}while(0)

#define RCC_USART1_CLK_ENABLE()				do{	uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB2ENR, RCC_APB2ENR_USART1);					\
												tempValue = READ_BIT(RCC->APB2ENR, RCC_APB2ENR_USART1);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_USART1_CLK_DISABLE()			 CLEAR_BIT(RCC->APB2ENR,RCC_APB2ENR_USART1)


/*
 * RCC APB1 Peripherals Clock Control Macro Definitions
 *
 */

#define RCC_SPI2_CLK_ENABLE()				do{	uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB1ENR1,RCC_APB1ENR1_SPI2);						\
												tempValue = READ_BIT(RCC->APB1ENR1,RCC_APB1ENR1_SPI2);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_SPI3_CLK_ENABLE()				do{	uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB1ENR1,RCC_APB1ENR1_SPI3);						\
												tempValue = READ_BIT(RCC->APB1ENR,RCC_APB1ENR1_SPI3);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_SPI2_CLK_DISABLE()				CLEAR_BIT(RCC->APB1ENR1,RCC_APB1ENR1_SPI2)
#define RCC_SPI3_CLK_DISABLE()				CLEAR_BIT(RCC->APB1ENR1,RCC_APB1ENR1_SPI3)

#define RCC_USART2_CLK_ENABLE()				do{	uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB1ENR1, RCC_APB1ENR1_USART2);					\
												tempValue = READ_BIT(RCC->APB1ENR1, RCC_APB1ENR1_USART2);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_USART3_CLK_ENABLE()				do{	uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB1ENR1, RCC_APB1ENR1_USART3);					\
												tempValue = READ_BIT(RCC->APB1ENR1, RCC_APB1ENR1_USART3);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_UART4_CLK_ENABLE()				do{	uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB1ENR1, RCC_APB1ENR1_UART4);					\
												tempValue = READ_BIT(RCC->APB1ENR1, RCC_APB1ENR1_UART4);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_UART5_CLK_ENABLE()				do{	uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB1ENR1, RCC_APB1ENR1_UART5);					\
												tempValue = READ_BIT(RCC->APB1ENR1, RCC_APB1ENR1_UART5);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_USART2_CLK_DISABLE()			 CLEAR_BIT(RCC->APB1ENR1,RCC_APB1ENR1_USART2)
#define RCC_USART3_CLK_DISABLE()			 CLEAR_BIT(RCC->APB1ENR1,RCC_APB1ENR1_USART3)
#define RCC_UART4_CLK_DISABLE()				 CLEAR_BIT(RCC->APB1ENR1,RCC_APB1ENR1_UART4)
#define RCC_UART5_CLK_DISABLE()				 CLEAR_BIT(RCC->APB1ENR1,RCC_APB1ENR1_UART5)


#define RCC_I2C1_CLK_ENABLE()				do{	uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB1ENR1, RCC_APB1ENR1_I2C1);					\
												tempValue = READ_BIT(RCC->APB1ENR1, RCC_APB1ENR1_I2C1);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_I2C2_CLK_ENABLE()				do{	uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB1ENR1, RCC_APB1ENR1_I2C2);					\
												tempValue = READ_BIT(RCC->APB1ENR1, RCC_APB1ENR1_I2C2);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_I2C3_CLK_ENABLE()				do{	uint32_t tempValue = 0;										\
												SET_BIT(RCC->APB1ENR1, RCC_APB1ENR1_I2C3);					\
												tempValue = READ_BIT(RCC->APB1ENR1, RCC_APB1ENR1_I2C3);		\
												UNUSED(tempValue);											\
												}while(0)

#define RCC_I2C1_CLK_DISABLE()			 	CLEAR_BIT(RCC->APB1ENR1,RCC_APB1ENR1_I2C1)
#define RCC_I2C2_CLK_DISABLE()				CLEAR_BIT(RCC->APB1ENR1,RCC_APB1ENR1_I2C2)
#define RCC_I2C3_CLK_DISABLE()			 	CLEAR_BIT(RCC->APB1ENR1,RCC_APB1ENR1_I2C3)


uint32_t RCC_GetSystemClock(void);
uint32_t RCC_GetHClock(void);
uint32_t RCC_GetPClock1(void);
uint32_t RCC_GetPClock2(void);



#endif /* INC_RCC_H_ */
