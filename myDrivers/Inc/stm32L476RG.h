/*
 * stm32L476RG.h
 *
 *  Created on: Aug 5, 2025
 *      Author: furkan
 */

#ifndef INC_STM32L476RG_H_
#define INC_STM32L476RG_H_

#include <stdint.h>
#include <string.h>
#include <stddef.h>

/*
 * Microprocessor Defines
 *
 */
#define NVIC_ISER0						( (uint32_t*)(0xE000E100) )



#define __IO volatile

#define SET_BIT(REG,BIT) 				( (REG) |=  (BIT) )
#define CLEAR_BIT(REG,BIT)				( (REG) &= ~(BIT) )
#define READ_BIT(REG,BIT)				( (REG) &   (BIT) )
#define UNUSED(x)						(void)x

typedef enum
{
	DISABLE = 0x0U,
	ENABLE = !DISABLE

}FunctionalState_t;


/*
 * IRQ Numbers of MCU == Vector Table
 *
 */

typedef enum
{
	EXTI0_IRQNumber     = 6,
	EXTI1_IRQNumber     = 7,
	EXTI2_IRQNumber     = 8,
	EXTI3_IRQNumber     = 9,
	EXTI15_10_IRQNumber = 40,
	SPI1_IRQNumber      = 35,
	USART2_IRQNumber    = 38

}IRQNumber_TypeDef_t;



/*
 *  Memory Base Addresses
 *
 */

#define FLASH_BASE_ADDR					(0x08000000UL) /* Flash Base Address  		   */
#define SRAM1_BASE_ADDR					(0x20000000UL) /* SRAM1 Base Address 96 Kbytes */
#define SRAM2_BASE_ADDR					(0x20018000UL) /* SRAM2 Base Address 32 Kbytes */


/*
 *  Peripheral Base Addresses
 *
 */

#define PERIPH_BASE_ADDR				(0x40000000UL) 				   /* Base Address for All Peripherals	*/

#define APB1_BASE_ADDR					PERIPH_BASE_ADDR 			   /*   APB1 Bus Domain Base Address	*/
#define APB2_BASE_ADDR					(PERIPH_BASE_ADDR + 0x0010000UL) /*   APB2 Bus Domain Base Address	*/
#define AHB1_BASE_ADDR					(PERIPH_BASE_ADDR + 0x0020000UL) /*   AHB1 Bus Domain Base Address	*/
#define AHB2_BASE_ADDR					(PERIPH_BASE_ADDR + 0x8000000UL) /*   AHB2 Bus Domain Base Address 	*/


/*
 *  APB1 Peripherals Base Addresses
 *
 */

#define TIM2_BASE_ADDR					(APB1_BASE_ADDR + 0x0000UL) 			/*   TIM2     Base Address 			*/
#define TIM3_BASE_ADDR					(APB1_BASE_ADDR + 0x0400UL) 			/*   TIM3     Base Address 			*/
#define TIM4_BASE_ADDR					(APB1_BASE_ADDR + 0x0800UL) 			/*   TIM4     Base Address 			*/
#define TIM5_BASE_ADDR					(APB1_BASE_ADDR + 0x0C00UL) 			/*   TIM5     Base Address 			*/
#define TIM6_BASE_ADDR					(APB1_BASE_ADDR + 0x1000UL) 			/*   TIM6     Base Address 			*/
#define TIM7_BASE_ADDR					(APB1_BASE_ADDR + 0x1400UL) 			/*   TIM7     Base Address 			*/
#define LCD_BASE_ADDR					(APB1_BASE_ADDR + 0x2400UL) 			/*   LCD      Base Address 			*/
#define RTC_BASE_ADDR					(APB1_BASE_ADDR + 0x2800UL) 			/*   RTC      Base Address 			*/
#define WWDG_BASE_ADDR					(APB1_BASE_ADDR + 0x2C00UL) 			/*   WWDG     Base Address 			*/
#define IWDG_BASE_ADDR					(APB1_BASE_ADDR + 0x3000UL) 			/*   IWDG     Base Address 			*/
#define SPI2_BASE_ADDR					(APB1_BASE_ADDR + 0x3800UL) 			/*   SPI2     Base Address 			*/
#define SPI3_BASE_ADDR					(APB1_BASE_ADDR + 0x3C00UL) 			/*   SPI3     Base Address 			*/
#define USART2_BASE_ADDR				(APB1_BASE_ADDR + 0x4400UL) 			/*   USART2   Base Address 			*/
#define USART3_BASE_ADDR				(APB1_BASE_ADDR + 0x4800UL) 			/*   USART3   Base Address 			*/
#define UART4_BASE_ADDR					(APB1_BASE_ADDR + 0x4C00UL) 			/*   UART4    Base Address 			*/
#define UART5_BASE_ADDR					(APB1_BASE_ADDR + 0x5000UL) 			/*   UART5    Base Address 			*/
#define I2C1_BASE_ADDR					(APB1_BASE_ADDR + 0x5400UL) 			/*   I2C1     Base Address 			*/
#define I2C2_BASE_ADDR					(APB1_BASE_ADDR + 0x5800UL) 			/*   I2C2     Base Address 			*/
#define I2C3_BASE_ADDR					(APB1_BASE_ADDR + 0x5C00UL) 			/*   I2C3     Base Address 			*/
#define CAN1_BASE_ADDR					(APB1_BASE_ADDR + 0x6400UL) 			/*   CAN1     Base Address 			*/
#define PWR_BASE_ADDR					(APB1_BASE_ADDR + 0x7000UL) 			/*   PWR      Base Address 			*/
#define DAC1_BASE_ADDR					(APB1_BASE_ADDR + 0x7400UL) 			/*   DAC1     Base Address 			*/
#define OPAMP_BASE_ADDR					(APB1_BASE_ADDR + 0x7800UL) 			/*   OPAMP    Base Address 			*/
#define LPTIM1_BASE_ADDR				(APB1_BASE_ADDR + 0x7C00UL) 			/*   LPTIM1   Base Address 			*/
#define LPUART1_BASE_ADDR				(APB1_BASE_ADDR + 0x8000UL) 			/*   LPUART1  Base Address		 	*/
#define SWPMI1_BASE_ADDR				(APB1_BASE_ADDR + 0x8800UL) 			/*   SWPMI1   Base Address 			*/
#define LPTIM2_BASE_ADDR				(APB1_BASE_ADDR + 0x9400UL) 			/*   LPTIM2   Base Address 			*/


/*
 *  APB2 Peripherals Base Addresses
 *
 */

#define SYSCFG_BASE_ADDR				(APB2_BASE_ADDR + 0x0000UL) 			/*   SYSCFG   Base Address 			*/
#define VREFBUF_BASE_ADDR				(APB2_BASE_ADDR + 0x0030UL)			    /*   VREFBUF  Base Address 			*/
#define COMP_BASE_ADDR					(APB2_BASE_ADDR + 0x0200UL)			    /*   COMP     Base Address 			*/
#define EXTI_BASE_ADDR					(APB2_BASE_ADDR + 0x0400UL) 			/*   EXTI     Base Address 			*/
#define FIREWALL_BASE_ADDR				(APB2_BASE_ADDR + 0x1C00UL) 			/*   FIREWALL Base Address 			*/
#define SDMMC1_BASE_ADDR				(APB2_BASE_ADDR + 0x2800UL)			    /*   SDMMC1   Base Address 			*/
#define TIM1_BASE_ADDR					(APB2_BASE_ADDR + 0x2C00UL)			    /*   TIM1     Base Address 			*/
#define SPI1_BASE_ADDR				    (APB2_BASE_ADDR + 0x3000UL)			    /*   SPI1     Base Address 			*/
#define TIM8_BASE_ADDR					(APB2_BASE_ADDR + 0x3400UL) 			/*   TIM8     Base Address	 		*/
#define USART1_BASE_ADDR				(APB2_BASE_ADDR + 0x3800UL)			    /*   USART1   Base Address 			*/
#define TIM15_BASE_ADDR					(APB2_BASE_ADDR + 0x4000UL)			    /*   TIM15    Base Address 			*/
#define TIM16_BASE_ADDR					(APB2_BASE_ADDR + 0x4400UL) 			/*   TIM16    Base Address 			*/
#define TIM17_BASE_ADDR					(APB2_BASE_ADDR + 0x4800UL) 			/*   TIM17    Base Address 			*/
#define SA1_BASE_ADDR					(APB2_BASE_ADDR + 0x5400UL) 			/*   SA1      Base Address 			*/
#define SA2_BASE_ADDR					(APB2_BASE_ADDR + 0x5800UL)			    /*   SA2      Base Address   		*/
#define DFSDM1_BASE_ADDR				(APB2_BASE_ADDR + 0x6000UL) 			/*   DFSDM1   Base Address 	        */


/*
 *  AHB1 Peripherals Base Addresses
 *
 */

#define DMA1_BASE_ADDR					(AHB1_BASE_ADDR + 0x0000UL) 			/*   DMA1           Base Address 	*/
#define DMA2_BASE_ADDR					(AHB1_BASE_ADDR + 0x0400UL) 			/*   DMA2           Base Address	*/
#define RCC_BASE_ADDR					(AHB1_BASE_ADDR + 0x1000UL) 			/*   RCC            Base Address 	*/
#define FlashRegisters_BASE_ADDR		(AHB1_BASE_ADDR + 0x2000UL) 			/*   FlashRegisters Base Address 	*/
#define CRC_BASE_ADDR					(AHB1_BASE_ADDR + 0x3000UL)				/*   CRC            Base Address 	*/
#define TSC_BASE_ADDR					(AHB1_BASE_ADDR + 0x4000UL) 			/*   TSC            Base Address 	*/


/*
 *  AHB2 Peripherals Base Addresses
 *
 */


#define GPIOA_BASE_ADDR					(AHB2_BASE_ADDR + 0x0000UL) 			/*   GPIOA    Base Address 		*/
#define GPIOB_BASE_ADDR					(AHB2_BASE_ADDR + 0x0400UL) 			/*   GPIOB 	  Base Address 		*/
#define GPIOC_BASE_ADDR					(AHB2_BASE_ADDR + 0x0800UL) 			/*   GPIOC    Base Address 		*/
#define GPIOD_BASE_ADDR					(AHB2_BASE_ADDR + 0x0C00UL) 			/*   GPIOD    Base Address 		*/
#define GPIOE_BASE_ADDR					(AHB2_BASE_ADDR + 0x1000UL)				/*   GPIOE    Base Address 		*/
#define GPIOF_BASE_ADDR					(AHB2_BASE_ADDR + 0x1400UL) 			/*   GPIOF    Base Address 		*/
#define GPIOG_BASE_ADDR					(AHB2_BASE_ADDR + 0x1800UL) 			/*   GPIOG    Base Address 		*/
#define GPIOH_BASE_ADDR					(AHB2_BASE_ADDR + 0x1C00UL) 			/*   GPIOH    Base Address 		*/
#define OTG_FS_BASE_ADDR				(AHB2_BASE_ADDR + 0x8040000UL) 			/*   OTG_FS   Base Address 		*/
#define ADC_BASE_ADDR					(AHB2_BASE_ADDR + 0x8060000UL) 			/*   ADC      Base Address 		*/
#define RNG_BASE_ADDR					(AHB2_BASE_ADDR + 0x8060800UL)  		/*   RNG      Base Address		*/


/*
 *  Peripheral Structure Definitions
 *
 */

typedef struct
{
	__IO uint32_t MODER;			/*!< GPIO Mode Register 											Address Offset = 0x0000 */
	__IO uint32_t OTYPER;			/*!< GPIO Output Type Register 										Address Offset = 0x0004 */
	__IO uint32_t OSPEEDR;			/*!< GPIO Output Speed Register 									Address Offset = 0x0008 */
	__IO uint32_t PUPDR;			/*!< GPIO Pull-up/Pull-down Register 								Address Offset = 0x000C */
	__IO uint32_t IDR;				/*!< GPIO Input Data Register 										Address Offset = 0x0010 */
	__IO uint32_t ODR;				/*!< GPIO Output Data Register 										Address Offset = 0x0014 */
	__IO uint32_t BSRR;				/*!< GPIO Bit Set/Reset Register									Address Offset = 0x0018 */
	__IO uint32_t LCKR;				/*!< GPIO Configuration Lock Register								Address Offset = 0x001C */
	__IO uint32_t AFR[2];			/*!< GPIO Alternate Function Register 								Address Offset = 0x0020 */
	__IO uint32_t BRR;				/*!< GPIO Bit Reset Register 		    							Address Offset = 0x0028 */
	__IO uint32_t ASCR;				/*!< GPIO Analog Switch Control Register 							Address Offset = 0x002C */

}GPIO_TypeDef_t;


typedef struct
{
	__IO uint32_t CR;					/*!< RCC Clock Control Register	 												Address Offset = 0x0000 */
	__IO uint32_t ICSCR;				/*!< RCC Internal Clock Sources Calibration Register	 						Address Offset = 0x0004 */
	__IO uint32_t CFGR;					/*!< RCC Clock Configuration Register	 										Address Offset = 0x0008 */
	__IO uint32_t PLLCFGR;				/*!< RCC PLL Configuration Register	 											Address Offset = 0x000C */
	__IO uint32_t PLLSAI1CFGR;			/*!< RCC PLLSAI1 Configuration Register	 										Address Offset = 0x0010 */
	__IO uint32_t PLLSAI2CFGR;			/*!< RCC PLLSAI2 Configuration Register									 		Address Offset = 0x0014 */
	__IO uint32_t CIER;					/*!< RCC Clock Interrupt Enable Register										Address Offset = 0x0018 */
	__IO uint32_t CIFR;					/*!< RCC Clock interrupt Flag Register	 										Address Offset = 0x001C */
	__IO uint32_t CICR;					/*!< RCC  Clock interrupt Clear Register	 									Address Offset = 0x0020 */
		 uint32_t RESERVED0;			/*!< Reserved															        Address Offset = 0x0024 */
	__IO uint32_t AHB1RSTR;				/*!< RCC AHB1 Peripheral Reset Register	 										Address Offset = 0x0028 */
	__IO uint32_t AHB2RSTR;				/*!< RCC AHB2 Peripheral Reset  Register									 	Address Offset = 0x002C */
	__IO uint32_t AHB3RSTR;				/*!< RCC AHB3 Peripheral Reset  Register	 									Address Offset = 0x0030 */
     	 uint32_t RESERVED1;			/*!< Reserved															        Address Offset = 0x0034 */
	__IO uint32_t APB1RSTR1;			/*!< RCC APB1 Peripheral Reset  Register 1	 									Address Offset = 0x0038 */
	__IO uint32_t APB1RSTR2;			/*!< RCC APB1 Peripheral Reset  Register 2	 									Address Offset = 0x003C */
	__IO uint32_t APB2RSTR;				/*!< RCC APB2 Peripheral Reset  Register		 						    	Address Offset = 0x0040 */
		 uint32_t RESERVED2;			/*!< Reserved															        Address Offset = 0x0044 */
	__IO uint32_t AHB1ENR;				/*!< RCC AHB1 Peripheral Clock Enable  Register	 								Address Offset = 0x0048 */
	__IO uint32_t AHB2ENR;				/*!< RCC AHB2 Peripheral Clock Enable  Register	 								Address Offset = 0x004C */
	__IO uint32_t AHB3ENR;				/*!< RCC AHB3 Peripheral Clock Enable  Register	 								Address Offset = 0x0050 */
		 uint32_t RESERVED3;			/*!< Reserved															        Address Offset = 0x0054 */
	__IO uint32_t APB1ENR1;				/*!< RCC APB1 Peripheral Clock Enable  Register 1	 							Address Offset = 0x0058 */
	__IO uint32_t APB1ENR2;				/*!< RCC APB1 Peripheral Clock Enable  Register 2	 							Address Offset = 0x005C */
	__IO uint32_t APB2ENR;				/*!< RCC APB2 Peripheral Clock Enable  Register	 								Address Offset = 0x0060 */
	 	 uint32_t RESERVED4;			/*!< Reserved															        Address Offset = 0x0064 */
	__IO uint32_t AHB1SMENR;			/*!< RCC AHB1 Peripheral Clocks Enable In Sleep And Stop Modes Register	 		Address Offset = 0x0068 */
	__IO uint32_t AHB2SMENR;			/*!< RCC AHB2 Peripheral Clocks Enable In Sleep And Stop Modes  Register	 	Address Offset = 0x006C */
	__IO uint32_t AHB3SMENR;			/*!< RCC AHB3 Peripheral Clocks Enable In Sleep And Stop Modes  Register	 	Address Offset = 0x0070 */
	 	 uint32_t RESERVED5;			/*!< Reserved															        Address Offset = 0x0074 */
	__IO uint32_t APB1SMENR1;			/*!< RCC APB1 Peripheral Clocks Enable In Sleep And Stop Modes  Register 1	 	Address Offset = 0x0078 */
	__IO uint32_t APB1SMENR2;			/*!< RCC APB1 Peripheral Clocks Enable In Sleep And Stop Modes  Register 2	 	Address Offset = 0x007C */
	__IO uint32_t APB2SMENR;			/*!< RCC APB2 Peripheral Clocks Enable In Sleep And Stop Modes  Register	 	Address Offset = 0x0080 */
		 uint32_t RESERVED6;			/*!< Reserved															        Address Offset = 0x0084 */
	__IO uint32_t CCIPR;				/*!< RCC Peripherals Independent Clock Configuration  Register	 				Address Offset = 0x0088 */
	  	 uint32_t RESERVED7;			/*!< Reserved															        Address Offset = 0x008C */
	__IO uint32_t BDCR;					/*!< RCC Backup Domain Control  Register	 									Address Offset = 0x0090 */
	__IO uint32_t CSR;					/*!< RCC Control/status  Register	 											Address Offset = 0x0094 */

}RCC_TypeDef_t;


typedef struct
{
	__IO uint32_t MEMRMP;				/*!< SYSCFG memory remap register   					 	    Address offset: 0x00 */
	__IO uint32_t CFGR1;				/*!< SYSCFG configuration register 1   					  	    Address offset: 0x04 */
	__IO uint32_t EXTICR[4];			/*!< SYSCFG external interrupt configuration register 1-4	    Address offset: 0x08 */
	__IO uint32_t SCSR;					/*!< SYSCFG SRAM2 control and status register				    Address offset: 0x18 */
	__IO uint32_t CFGR2;				/*!< SYSCFG configuration register 2   					 	    Address offset: 0x1C */
	__IO uint32_t SWPR;					/*!< SYSCFG SRAM2 write protection register 					Address offset: 0x20 */
	__IO uint32_t SKR;					/*!< SYSCFG SRAM2 key register   							    Address offset: 0x24 */

}SSYSCFG_TypeDef_t;


typedef struct
{
	__IO uint32_t IMR1;					/*!< Interrupt mask register 1 									Address offset: 0x00   	   */
	__IO uint32_t EMR1;					/*!< Event mask register 1  									Address offset: 0x04   */
	__IO uint32_t RTSR1;				/*!< Rising trigger selection register 1    					Address offset: 0x08  */
	__IO uint32_t FTSR1;				/*!< Falling trigger selection register 1 						Address offset: 0x0C   */
	__IO uint32_t SWIER1;				/*!< Software interrupt event register 1 						Address offset: 0x10   */
	__IO uint32_t PR1;					/*!< Pending register 1  						   				Address offset: 0x14 	   */
	__IO uint32_t IMR2;					/*!< Interrupt mask register 2   								Address offset: 0x20   */
	__IO uint32_t EMR2;					/*!< Event mask register 2  									Address offset: 0x24   */
	__IO uint32_t RTSR2;				/*!< Rising trigger selection register 2  						Address offset: 0x28	   */
	__IO uint32_t FTSR2;				/*!< Falling trigger selection register 2    					Address offset: 0x2C  */
	__IO uint32_t SWIER2;				/*!< Software interrupt event register 2  						Address offset: 0x30   */
	__IO uint32_t PR2;					/*!< Pending register 2   										Address offset: 0x34   	   */

}EXTI_TypeDef_t;


typedef struct
{
	__IO uint32_t CR1;					/*!< SPI control register 1        	   			 Address offset: 0x00 */
	__IO uint32_t CR2;                  /*!< SPI control register 2          		     Address offset: 0x04 */
	__IO uint32_t SR;					/*!< SPI status register               			 Address offset: 0x08 */
	__IO uint32_t DR;					/*!< SPI data register           	   			 Address offset: 0x0C */
	__IO uint32_t CRCPR;				/*!< SPI CRC polynomial register       			 Address offset: 0x10 */
	__IO uint32_t RXCRCR;				/*!< SPI Rx CRC register     	       			 Address offset: 0x14 */
	__IO uint32_t TXCRCR;				/*!< SPI Tx CRC register      		   			 Address offset: 0x18 */

}SPI_TypeDef_t;



typedef struct
{
	__IO uint32_t CR1;					/*!< USART control register 1		   			 Address offset: 0x00  */
	__IO uint32_t CR2;					/*!< USART control register 2                    Address offset: 0x04  */
	__IO uint32_t CR3;					/*!< USART control register 3		 			 Address offset: 0x08  */
	__IO uint32_t BRR;					/*!< USART baud rate register         			 Address offset: 0x0C  */
	__IO uint32_t GTPR;					/*!< USART guard time and prescaler register  	 Address offset: 0x10  */
	__IO uint32_t RTOR;					/*!< USART receiver timeout register  			 Address offset: 0x14  */
	__IO uint32_t RQR;					/*!< USART request register         			 Address offset: 0x18  */
	__IO uint32_t ISR;					/*!< USART interrupt and status register    	 Address offset: 0x1C  */
	__IO uint32_t ICR;					/*!< USART interrupt flag clear register     	 Address offset: 0x20  */
	__IO uint32_t RDR;					/*!< USART receive data register            	 Address offset: 0x24  */
	__IO uint32_t TDR;					/*!< USART transmit data register           	 Address offset: 0x28  */

}USART_TypeDef_t;



typedef struct
{
	__IO uint32_t CR1;					/*!< I2C control register 1		   				 Address offset: 0x00  */
	__IO uint32_t CR2;					/*!< I2C control register 2                    	 Address offset: 0x04  */
	__IO uint32_t OAR1;					/*!< I2C own address 1 register                  Address offset: 0x08  */
	__IO uint32_t OAR2;					/*!< I2C own address 2 register                  Address offset: 0x0C  */
	__IO uint32_t TIMINGR;				/*!< I2C timing register                   		 Address offset: 0x10  */
	__IO uint32_t TIMEOUTR;				/*!< I2C timeout register                    	 Address offset: 0x14  */
	__IO uint32_t ISR;					/*!< I2C interrupt and status register           Address offset: 0x18  */
	__IO uint32_t ICR;					/*!< I2C interrupt clear register                Address offset: 0x1C  */
	__IO uint32_t PECR;					/*!< I2C PEC register                    		 Address offset: 0x20  */
	__IO uint32_t RXDR;					/*!< I2C receive data register                   Address offset: 0x24  */
	__IO uint32_t TXDR;					/*!< I2C transmit data register                  Address offset: 0x28  */
}I2C_TypeDef_t;


/* Basis address definitions */

#define GPIOA 							( (GPIO_TypeDef_t *)(GPIOA_BASE_ADDR)	 )
#define GPIOB							( (GPIO_TypeDef_t *)(GPIOB_BASE_ADDR)	 )
#define GPIOC 							( (GPIO_TypeDef_t *)(GPIOC_BASE_ADDR)	 )
#define GPIOD 							( (GPIO_TypeDef_t *)(GPIOD_BASE_ADDR)	 )
#define GPIOE     						( (GPIO_TypeDef_t *)(GPIOE_BASE_ADDR)	 )
#define GPIOF							( (GPIO_TypeDef_t *)(GPIOF_BASE_ADDR)	 )
#define GPIOG 							( (GPIO_TypeDef_t *)(GPIOG_BASE_ADDR)	 )
#define GPIOH 							( (GPIO_TypeDef_t *)(GPIOH_BASE_ADDR)	 )

#define RCC 							( (RCC_TypeDef_t *)(RCC_BASE_ADDR)       )

#define SYSCFG							( (SSYSCFG_TypeDef_t *)(SYSCFG_BASE_ADDR))

#define EXTI 							( (EXTI_TypeDef_t *)(EXTI_BASE_ADDR)     )

#define SPI1							( (SPI_TypeDef_t *)(SPI1_BASE_ADDR) 	 )
#define SPI2							( (SPI_TypeDef_t *)(SPI2_BASE_ADDR)      )
#define SPI3							( (SPI_TypeDef_t *)(SPI3_BASE_ADDR)		 )

#define USART1							( (USART_TypeDef_t *)(USART1_BASE_ADDR)  )
#define USART2							( (USART_TypeDef_t *)(USART2_BASE_ADDR)  )
#define USART3							( (USART_TypeDef_t *)(USART3_BASE_ADDR)  )
#define UART4							( (USART_TypeDef_t *)(UART4_BASE_ADDR)   )
#define UART5							( (USART_TypeDef_t *)(UART5_BASE_ADDR)   )

#define I2C1							( (I2C_TypeDef_t*)(I2C1_BASE_ADDR) 	     )
#define I2C2							( (I2C_TypeDef_t*)(I2C2_BASE_ADDR) 		 )
#define I2C3							( (I2C_TypeDef_t*)(I2C3_BASE_ADDR)       )



#define RCC_AHB2ENR_GPIOAEN_Pos			(0U)									// RCC AHB2ENR Register GPIOAEN Bit Position
#define RCC_AHB2ENR_GPIOAEN_Msk			(0x1 << RCC_AHB2ENR_GPIOAEN_Pos)		// RCC AHB2ENR Register GPIOAEN Bit Mask
#define RCC_AHB2ENR_GPIOAEN				RCC_AHB2ENR_GPIOAEN_Msk					// RCC AHB2ENR Register GPIOAEN Macro

#define RCC_AHB2ENR_GPIOBEN_Pos			(1U)									// RCC AHB2ENR Register GPIOBEN Bit Position
#define RCC_AHB2ENR_GPIOBEN_Msk			(0x1 << RCC_AHB2ENR_GPIOBEN_Pos)		// RCC AHB2ENR Register GPIOBEN Bit Mask
#define RCC_AHB2ENR_GPIOBEN				RCC_AHB2ENR_GPIOBEN_Msk					// RCC AHB2ENR Register GPIOBEN Macro

#define RCC_AHB2ENR_GPIOCEN_Pos			(2U)									// RCC AHB2ENR Register GPIOCEN Bit Position
#define RCC_AHB2ENR_GPIOCEN_Msk			(0x1 << RCC_AHB2ENR_GPIOCEN_Pos)		// RCC AHB2ENR Register GPIOCEN Bit Mask
#define RCC_AHB2ENR_GPIOCEN				RCC_AHB2ENR_GPIOCEN_Msk					// RCC AHB2ENR Register GPIOCEN Macro

#define RCC_AHB2ENR_GPIODEN_Pos			(3U)									// RCC AHB2ENR Register GPIODEN Bit Position
#define RCC_AHB2ENR_GPIODEN_Msk			(0x1 << RCC_AHB2ENR_GPIODEN_Pos)		// RCC AHB2ENR Register GPIODEN Bit Mask
#define RCC_AHB2ENR_GPIODEN				RCC_AHB2ENR_GPIODEN_Msk					// RCC AHB2ENR Register GPIODEN Macro

#define RCC_AHB2ENR_GPIOEEN_Pos			(4U)									// RCC AHB2ENR Register GPIOEEN Bit Position
#define RCC_AHB2ENR_GPIOEEN_Msk			(0x1 << RCC_AHB2ENR_GPIOEEN_Pos)		// RCC AHB2ENR Register GPIOEEN Bit Mask
#define RCC_AHB2ENR_GPIOEEN				RCC_AHB2ENR_GPIOEEN_Msk					// RCC AHB2ENR Register GPIOEEN Macro

#define RCC_AHB2ENR_GPIOFEN_Pos			(5U)									// RCC AHB2ENR Register GPIOFEN Bit Position
#define RCC_AHB2ENR_GPIOFEN_Msk			(0x1 << RCC_AHB2ENR_GPIOFEN_Pos)		// RCC AHB2ENR Register GPIOFEN Bit Mask
#define RCC_AHB2ENR_GPIOFEN				RCC_AHB2ENR_GPIOFEN_Msk					// RCC AHB2ENR Register GPIOFEN Macro

#define RCC_AHB2ENR_GPIOGEN_Pos			(6U)									// RCC AHB2ENR Register GPIOGEN Bit Position
#define RCC_AHB2ENR_GPIOGEN_Msk			(0x1 << RCC_AHB2ENR_GPIOGEN_Pos)		// RCC AHB2ENR Register GPIOGEN Bit Mask
#define RCC_AHB2ENR_GPIOGEN				RCC_AHB2ENR_GPIOGEN_Msk					// RCC AHB2ENR Register GPIOGEN Macro

#define RCC_AHB2ENR_GPIOHEN_Pos			(7U)									// RCC AHB2ENR Register GPIOHEN Bit Position
#define RCC_AHB2ENR_GPIOHEN_Msk			(0x1 << RCC_AHB2ENR_GPIOHEN_Pos)		// RCC AHB2ENR Register GPIOHEN Bit Mask
#define RCC_AHB2ENR_GPIOHEN				RCC_AHB2ENR_GPIOHEN_Msk					// RCC AHB2ENR Register GPIOHEN Macro



#define RCC_APB2ENR_SYSCFG_Pos			(0U)									// RCC APB2ENR Register SYSCFG Bit Position
#define RCC_APB2ENR_SYSCFG_Msk			(0x1 << RCC_APB2ENR_SYSCFG_Pos)			// RCC APB2ENR Register SYSCFG Bit Mask
#define RCC_APB2ENR_SYSCFGEN			RCC_APB2ENR_SYSCFG_Msk					// RCC APB2ENR Register SYSCFG Macro

#define RCC_APB2ENR_SPI1_Pos			(12U)									// RCC APB2ENR Register SPI1 Bit Position
#define RCC_APB2ENR_SPI1_Msk			(0x1 << RCC_APB2ENR_SPI1_Pos)			// RCC APB2ENR Register SPI1 Bit Mask
#define RCC_APB2ENR_SPI1				RCC_APB2ENR_SPI1_Msk					// RCC APB2ENR Register SPI1 Macro

#define RCC_APB2ENR_USART1_Pos			(14U)									// RCC APB2ENR Register USART1 Bit Position
#define RCC_APB2ENR_USART1_Msk			(0x1 << RCC_APB2ENR_USART1_Pos)			// RCC APB2ENR Register USART1 Bit Mask
#define RCC_APB2ENR_USART1				RCC_APB2ENR_USART1_Msk					// RCC APB2ENR Register USART1 Macro



#define RCC_APB1ENR1_SPI2_Pos			(14U)									// RCC APB1ENR Register SPI2 Bit Position
#define RCC_APB1ENR1_SPI2_Msk			(0x1 << RCC_APB1ENR1_SPI2_Pos)			// RCC APB1ENR Register SPI2 Bit Mask
#define RCC_APB1ENR1_SPI2				RCC_APB1ENR1_SPI2_Msk					// RCC APB1ENR Register SPI2 Macro

#define RCC_APB1ENR1_SPI3_Pos			(15U)									// RCC APB1ENR Register SPI3 Bit Position
#define RCC_APB1ENR1_SPI3_Msk			(0x1 << RCC_APB1ENR1_SPI3_Pos)			// RCC APB1ENR Register SPI3 Bit Mask
#define RCC_APB1ENR1_SPI3				RCC_APB1ENR1_SPI3_Msk					// RCC APB1ENR Register SPI3 Macro

#define RCC_APB1ENR1_USART2_Pos			(17U)									// RCC APB1ENR Register USART2 Bit Position
#define RCC_APB1ENR1_USART2_Msk			(0x1U << RCC_APB1ENR1_USART2_Pos)		// RCC APB1ENR Register USART2 Bit Mask
#define RCC_APB1ENR1_USART2				RCC_APB1ENR1_USART2_Msk					// RCC APB1ENR Register USART2 Macro

#define RCC_APB1ENR1_USART3_Pos			(18U)									// RCC APB1ENR Register USART3 Bit Position
#define RCC_APB1ENR1_USART3_Msk			(0x1U << RCC_APB1ENR1_USART3_Pos)		// RCC APB1ENR Register USART3 Bit Mask
#define RCC_APB1ENR1_USART3				RCC_APB1ENR1_USART2_Msk					// RCC APB1ENR Register USART3 Macro


#define RCC_APB1ENR1_UART4_Pos			(19U)									// RCC APB1ENR Register UART4 Bit Position
#define RCC_APB1ENR1_UART4_Msk			(0x1U << RCC_APB1ENR1_UART4_Pos)		// RCC APB1ENR Register UART4 Bit Mask
#define RCC_APB1ENR1_UART4				RCC_APB1ENR1_UART4_Msk					// RCC APB1ENR Register UART4 Macro

#define RCC_APB1ENR1_UART5_Pos			(20U)									// RCC APB1ENR Register UART5 Bit Position
#define RCC_APB1ENR1_UART5_Msk			(0x1U << RCC_APB1ENR1_UART5_Pos)		// RCC APB1ENR Register UART5 Bit Mask
#define RCC_APB1ENR1_UART5				RCC_APB1ENR1_UART5_Msk					// RCC APB1ENR Register UART5 Macro

#define RCC_APB1ENR1_I2C1_Pos			(21U)									// RCC APB1ENR Register I2C1 Bit Position
#define RCC_APB1ENR1_I2C1_Msk			(0x1U << RCC_APB1ENR1_I2C1_Pos)			// RCC APB1ENR Register I2C1 Bit Mask
#define RCC_APB1ENR1_I2C1				RCC_APB1ENR1_I2C1_Msk					// RCC APB1ENR Register I2C1 Macro

#define RCC_APB1ENR1_I2C2_Pos			(22U)									// RCC APB1ENR Register I2C2 Bit Position
#define RCC_APB1ENR1_I2C2_Msk			(0x1U << RCC_APB1ENR1_I2C2_Pos)			// RCC APB1ENR Register I2C2 Bit Mask
#define RCC_APB1ENR1_I2C2				RCC_APB1ENR1_I2C2_Msk					// RCC APB1ENR Register I2C2 Macro

#define RCC_APB1ENR1_I2C3_Pos			(23U)									// RCC APB1ENR Register I2C3 Bit Position
#define RCC_APB1ENR1_I2C3_Msk			(0x1U << RCC_APB1ENR1_I2C3_Pos)			// RCC APB1ENR Register I2C3 Bit Mask
#define RCC_APB1ENR1_I2C3				RCC_APB1ENR1_I2C3_Msk					// RCC APB1ENR Register I2C3 Macro

#define SPI_SR_BUSY						(7U)
#define SPI_SR_TXE						(1U)
#define SPI_SR_RXNE						(0U)

#define SPI_CR1_SPE						(6U)
#define SPI_CR1_DFF						(11U)

#define SPI_CR2_TXEIE 					(7U)
#define SPI_CR2_RXNEIE 					(6U)


#define USART_ISR_TXE					(7U)
#define USART_ISR_TC					(6U)
#define USART_ISR_RXNE					(5U)

#define USART_CR1_TxEIE					(7U)
#define USART_CR1_RxNEIE				(5U)
#define USART_CR1_UE					(0U)

#define USART_CR2_STOP					(12U)

#define I2C_CR1_PE						(0U)


/*
 * Flag Definitions
 *
 */
#define SPI_TXE_FLAG					(0x1U << SPI_SR_TXE)
#define SPI_BUSY_FLAG					(0x1U << SPI_SR_BUSY)
#define SPI_RXNE_FLAG					(0x1U << SPI_SR_RXNE)

#define USART_TXE_FLAG					(0x1U << USART_ISR_TXE)
#define USART_TC_FLAG					(0x1U << USART_ISR_TC)
#define USART_RXNE_FLAG					(0x1U << USART_ISR_RXNE)



#include "RCC.h"
#include "GPIO.h"
#include "EXTI.h"
#include "SPI.h"
#include "USART.h"
#include "I2C.h"


#endif /* INC_STM32L476RG_H_ */
