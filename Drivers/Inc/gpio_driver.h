/*
 * gpio_driver.h
 *
 *  Created on: Oct 5, 2026
 *      Author: rajat
 */


/* This is a gpio header file which allows the user to configure the required GPIOx. */

#ifndef INC_GPIO_DRIVER_H_
#define INC_GPIO_DRIVER_H_


#include "stm32f407xx.h"


/**********************************************************************************************
 *						GPIO Configuration and Handle Structural Definitions				  *
 **********************************************************************************************/

/* 
 *  This is the Configuration structure for a GPIO pin.
 */

typedef struct {
    u8 PinNumber;                          /*!< possible values from @GPIO_PIN >*/
    u8 PinMode;                            /*!< possible values from @GPIO_MODES >*/
    u8 PinOPType;                          /*!< possible values from @GPIO_OTYPE >*/
    u8 PinSpeed;                           /*!< possible values from @GPIO_SPEED >*/
    u8 PinPuPdControl;                     /*!< possible values from @GPIO_PUPD >*/
    u8 PinAltFunction;                     /*!< possible values from @GPIO_ALT >*/
} GPIO_PinConfig_t;


/* 
 * This is the Handle structure for a GPIO pin
 */

typedef struct {
    GPIO_TypeDef *pGPIOx;                       /*!< This holds the base address of the GPIO port to which the pin belongs >*/
    GPIO_PinConfig_t GPIO_PinConfig;            /*!< This holds the GPIO pin configurations done by the user/maker >*/
} GPIO_Handle_t;



/**********************************************************************************************
 *						All the possible Values for Configuring USART						  *
 **********************************************************************************************/

/* 
 *  @GPIO_PIN
 *  GPIO possible pin numbers
 */
#define GPIO_PIN_0              0          
#define GPIO_PIN_1              1
#define GPIO_PIN_2              2
#define GPIO_PIN_3              3
#define GPIO_PIN_4              4
#define GPIO_PIN_5              5
#define GPIO_PIN_6              6
#define GPIO_PIN_7              7
#define GPIO_PIN_8              8
#define GPIO_PIN_9              9
#define GPIO_PIN_10             10
#define GPIO_PIN_11             11
#define GPIO_PIN_12             12
#define GPIO_PIN_13             13
#define GPIO_PIN_14             14
#define GPIO_PIN_15             15



/* 
 *  @GPIO_MODES
 *  GPIO pin possible modes
 */
#define GPIO_MODE_INPUT         0b00
#define GPIO_MODE_OUTPUT        0b01
#define GPIO_MODE_ALTFN         0b10
#define GPIO_MODE_ANALOG        0b11
#define GPIO_MODE_IT_FT         0b100           /*!< Interrupt Falling Edge >*/
#define GPIO_MODE_IT_RT         0b101           /*!< Interrupt Rising Edge >*/
#define GPIO_MODE_IT_RFT        0b110           /*!< Interrupt Rising Falling Edge >*/

/* 
 *  @GPIO_OTYPE 
 *  GPIO pin possible output types
 */
#define GPIO_OTYPE_PP           0b0             /*!< Push-Pull Mode >*/
#define GPIO_OTYPE_OD           0b1             /*!< Open-drain Mode >*/

/* 
 *  @GPIO_SPEED
 *  GPIO pin possible speeds
 */
#define GPIO_OSPEED_L           0b00
#define GPIO_OSPEED_M           0b01
#define GPIO_OSPEED_H           0b10
#define GPIO_OSPEED_VH          0b11

/* 
 *  @GPIO_PUPD
 *  GPIO pin pull-up or pull-down modes
 */
#define GPIO_PUPD_NONE          0b00
#define GPIO_PUPD_PU            0b01
#define GPIO_PUPD_PD            0b10
#define GPIO_PUPD_RESERVED      0b11


/*
 *  @GPIO_ALT
 *  GPIO pin Alternate Function modes
 */

#define GPIO_ALTFN_MODE_0		0
#define GPIO_ALTFN_MODE_1		1
#define GPIO_ALTFN_MODE_2		2
#define GPIO_ALTFN_MODE_3		3
#define GPIO_ALTFN_MODE_4		4
#define GPIO_ALTFN_MODE_5		5
#define GPIO_ALTFN_MODE_6		6
#define GPIO_ALTFN_MODE_7		7
#define GPIO_ALTFN_MODE_8		8
#define GPIO_ALTFN_MODE_9		9
#define GPIO_ALTFN_MODE_10		10
#define GPIO_ALTFN_MODE_11		11
#define GPIO_ALTFN_MODE_12		12
#define GPIO_ALTFN_MODE_13		13
#define GPIO_ALTFN_MODE_14		14
#define GPIO_ALTFN_MODE_15		15


/* *****************************************************************************************
 *                               APIs supported by this driver                             *
 *******************************************************************************************/

/* 
 *  Peripheral clock setup
 */


void GPIO_PeriClockControl(GPIO_TypeDef *pGPIOx, u8 EnorDi);

/* 
 *  Init & DeInit
 */

void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_TypeDef* pGPIOx);        /*!< By this we will get the base address of the respective GPIO port to be reset >*/




/* 
 *  Data Read & Write
 */

u8 GPIO_ReadInputPin(GPIO_TypeDef* pGPIOx, u8 PinNumber);
u16 GPIO_ReadInputPort(GPIO_TypeDef* pGPIOx);
void GPIO_WriteOutputPin(GPIO_TypeDef* pGPIOx, u8 PinNumber, u8 Value);
void GPIO_WriteOutputPort(GPIO_TypeDef* pGPIOx, u16 Value);
void GPIO_ToggleOutputPin(GPIO_TypeDef* pGPIOx, u8 PinNumber);

/* 
 *  IRQ Configuration and ISR handling
 */

void GPIO_IRQEnOrDi(u8 IRQNumber, u8 EnorDi);
void GPIO_IRQPriorityConfig(u8 IRQNumber, u8 IRQPriority);
void GPIO_ISRHandling(u8 PinNumber);







#endif /* GPIO_DRIVER_H_ */
