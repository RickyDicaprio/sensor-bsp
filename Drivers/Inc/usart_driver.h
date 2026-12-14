/*
 * usart_driver.h
 *
 *  Created on: Oct 25, 2026
 *      Author: rajat
 */

#ifndef INC_USART_DRIVER_H_
#define INC_USART_DRIVER_H_


#include "stm32f407xx.h"



/**********************************************************************************************
 *						USARTx Configuration and Handle Structural Definitions
 **********************************************************************************************/

/*
 *  Configuration Structure of USARTx
 */

typedef struct {
	u8 Mode;						/*!< possible values from @USART Modes >*/
	u32 BaudRate;					/*!< possible values from @USART Baud Rates >*/
	u8 NoOfStopBits;				/*!< possible values from @USART Stop Bits >*/
	u8 WordLength;					/*!< possible values from @USART Word Length >*/
	u8 ParityControl;				/*!< possible values from @USART Parity Control >*/
	u8 HWFlowControl;				/*!< possible values from @USART HWFlowControl >*/
} USARTx_Config_t;


/*
 *  Handle Structure of USARTx
 */

typedef struct {
	USARTx_TypeDef* pUSARTx;
	USARTx_Config_t USARTx_Config;
	u8 TxState;
	u8 RxState;
	u8* pTxBuffer;
	u8* pRxBuffer;
	u32 TxLen;
	u32 RxLen;
} USARTx_Handle_t;





/*
 *	USART States
 */
#define USART_READY		0
#define USART_BUSY_TX	1
#define USART_BUSY_RX	2

/*
 *	USART Application Call Back Events
 */
#define USART_EVENT_TX_CMPLT 	0
#define USART_EVENT_RX_CMPLT 	1


/**********************************************************************************************
 *						All the possible Values for Configuring USART
 **********************************************************************************************/

/*
 * 	@USART Modes
 */

#define USART_MODE_TX		0
#define USART_MODE_RX		1
#define USART_MODE_TXRX		2


/*
 *	@USART Baud Rates
 */

#define USART_BAUD_1200				1200UL
#define USART_BAUD_2400				2400UL
#define USART_BAUD_9600				9600UL
#define USART_BAUD_19200 			19200UL
#define USART_BAUD_38400 			38400UL
#define USART_BAUD_57600 			57600UL
#define USART_BAUD_115200 			115200UL
#define USART_BAUD_230400 			230400UL
#define USART_BAUD_460800 			460800UL
#define USART_BAUD_921600 			921600UL
#define USART_BAUD_2M 				2000000UL
#define USART_BAUD_3M 				3000000UL


/*
 *	@USART Stop Bits
 */

#define USART_STOPBITS_1				0
#define USART_STOPBITS_0_5				1
#define USART_STOPBITS_2				2
#define USART_STOPBITS_1_5				3


/*
 *	@USART Word Length
 */

#define USART_WORDLEN_8				0
#define USART_WORDLEN_9				1


/*
 *	@USART Parity Control
 */

#define USART_PARITY_DI				0
#define USART_PARITY_EVEN			1
#define USART_PARITY_ODD			2


/*
 *@USART HWFlowControl
 */
#define USART_HWFLOWCTRL_NONE    	0
#define USART_HWFLOWCTRL_RTS    	1
#define USART_HWFLOWCTRL_CTS    	2
#define USART_HWFLOWCTRL_CTS_RTS	3




/**********************************************************************************************
 *						Different Flags in the Status Register
 **********************************************************************************************/

/*
 * 	@Status Flags in SR Register
 */

#define USART_SR_PE					0
#define USART_SR_FE					1
#define USART_SR_NF					2
#define USART_SR_ORE				3
#define USART_SR_IDLE				4
#define USART_SR_RXNE				5
#define USART_SR_TC					6
#define USART_SR_TXE				7
#define USART_SR_LBD				8
#define USART_SR_CTS				9




/**********************************************************************************************
 *						APIs Supported by this Driver
 **********************************************************************************************/

/*
 *  Peripheral Clock Enable
 */

void USART_PeriClockControl(USARTx_TypeDef* pUSARTx, u8 EnOrDi);		/*!<  >*/

/*
 * 	Init & DeInit Operations
 */

void USART_Init(USARTx_Handle_t *pUSARTx_Handle);		/*!<  >*/
void USART_DeInit(USARTx_Handle_t *pUSARTx);			/*!<  >*/

/*
 *	Read & Write Operations
 */

void USART_SetBaudRate(USARTx_TypeDef *pUSARTx, u32 BaudRate);
void USART_SendData(USARTx_Handle_t *pUSARTx_Handle, u8 *pTxBuffer, u32 Len);			/*!<  >*/
void USART_RecieveData(USARTx_Handle_t *pUSARTx_Handle, u8 *pRxBuffer, u32 Data);		/*!<  >*/
u8 USART_SendDataIT(USARTx_Handle_t* pUSARTx_Handle, u8 *pTxBuffer, u32 Len);					/*!<  >*/
u8 USART_RecieveDataIT(USARTx_Handle_t* pUSARTx_Handle, u8 *pRxBuffer, u32 Data);				/*!<  >*/



/*
 * IRQ Configuration and ISR handling
 */
void USART_IRQPriorityConfig(u8 IRQNumber, u32 IRQPriority);		/*!<  >*/
void USART_IRQInterruptConfig(u8 IRQNumber, u8 EnorDi);				/*!<  >*/
void USART_IRQHandling(USARTx_Handle_t *pHandle);					/*!<  >*/

/*
 * Other Peripheral Control APIs
 */
void USART_PeripheralControl(USARTx_TypeDef *pUSARTx, u8 EnOrDi);		/*!<  >*/
u8 USART_GetFlagStatus(USARTx_TypeDef *pUSARTx , u8 FlagName);			/*!< returns the status of the Flag from the status register  >*/
void USART_ClearFlag(USARTx_TypeDef *pUSARTx, u16 StatusFlagName);		/*!<  >*/

/*
 * Application callback
 */
void USART_ApplicationEventCallback(USARTx_Handle_t *pUSARTHandle,u8 AppEv);

#endif /* USART_DRIVER_H_ */
