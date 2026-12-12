/*
 * rcc_driver.h
 *
 *  Created on: Nov 29, 2026
 *      Author: rajat
 */

#ifndef INC_RCC_DRIVER_H_
#define INC_RCC_DRIVER_H_


#include "stm32f407xx.h"

// Returns the APB1 value
u32 RCC_GetPCLK1Value(void);

// Returns the APB2 value
u32 RCC_GetPCLK2Value(void);

// Returns the PLL Clock Output
u32 RCC_GetPLLOutputClock(void);


#endif /* INC_RCC_DRIVER_H_ */
