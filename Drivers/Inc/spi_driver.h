/*
 * spi_driver.h
 *
 *  Created on: Dec 2, 2026
 *      Author: rajat
 */

#ifndef INC_SPI_DRIVER_H_
#define INC_SPI_DRIVER_H_


#include "stm32f407xx.h"



/**********************************************************************************************
 *						SPI Configuration and Handle Structural Definitions					  *											  *
 **********************************************************************************************/


/*
 * Configuration Structure of SPIx
 */

typedef struct {
	u8 DeviceMode;			/*!< possible values from @SPI_DeviceMode >*/
	u8 BusConfig;			/*!< possible values from @SPI_BusConfig >*/
	u8 BaudRate;			/*!< possible values from @SPI_BaudRate >*/
	u8 DFF;          		/*!< possible values from @SPI_DataFrameFormat >*/
	u8 CPOL;				/*!< possible values from @SPI_ClockPolarity >*/
	u8 CPHA;				/*!< possible values from @SPI_ClockPhase >*/
	u8 SSM;					/*!< possible values from @SPI_SoftwareSlaveManagement >*/
} SPIx_Config_t;

/*
 * Handle Structure of SPIx
 */

typedef struct {
	SPIx_TypeDef* pSPIx; 			/*!< This holds the base address of the SPIx >*/
	SPIx_Config_t SPIx_Config;		/*!< This holds the SPIx configurations done by the user/maker >*/
	u8* pRxBuffer;
	u8* pTxBuffer;
	u8 TxState;
	u8 RxState;
	u32 TxLen;
	u32 RxLen;
} SPIx_Handle_t;



/**********************************************************************************************
 *						All the possible Values for Configuring SPI						  	  *
 **********************************************************************************************/

/*
 *  Tx States
 */
#define SPI_READY		0
#define SPI_BUSY_TX		1
#define SPI_BUSY_RX		2


/*
 *  Possible SPI Application Events
 */
#define SPI_EVEN_TX_CMPLT		0
#define SPI_EVEN_RX_CMPLT		1
#define SPI_EVEN_OVR_EROR		2


/*
 *  @SPI_DeviceMode
 */

#define SPI_DEVICE_MODE_MASTER		1
#define SPI_DEVICE_MODE_SLAVE		0

/*
 *  @SPI_BusConfig
 */

#define SPI_BUS_CONFIG_FD				1
#define SPI_BUS_CONFIG_HD 				2
#define SPI_BUS_CONFIG_SIMPLEX_RX		3

/*
 * @SPI_BaudRate
 */

#define SPI_CLOCK_PRESCALER_2		0
#define SPI_CLOCK_PRESCALER_4		1
#define SPI_CLOCK_PRESCALER_8		2
#define SPI_CLOCK_PRESCALER_16		3
#define SPI_CLOCK_PRESCALER_32		4
#define SPI_CLOCK_PRESCALER_64		5
#define SPI_CLOCK_PRESCALER_128		6
#define SPI_CLOCK_PRESCALER_256		7

/*
 * @SPI_DataFrameFormat
 */

#define SPI_DFF_8		0
#define SPI_DFF_16		1


/*
 * @SPI_ClockPolarity
 */

#define SPI_CPOL_0		0
#define SPI_CPOL_1		1


/*
 * @SPI_ClockPhase
 */

#define SPI_CPHA_0		0
#define SPI_CPHA_1		1

/*
 *  @SPI_SoftwareSlaveManagement
 */

#define SPI_SSM_HW		0
#define SPI_SSM_SW		1


/**********************************************************************************************
 *						Different Flags in the Status Register
 **********************************************************************************************/

#define SPI_FLAG_RXNE		(1 << SPI_SR_RXNE)
#define SPI_FLAG_TXE		(1 << SPI_SR_TXE)
#define SPI_FLAG_CHSIDE		(1 << SPI_SR_CHSIDE)
#define SPI_FLAG_UDR		(1 << SPI_SR_UDR)
#define SPI_FLAG_CRCERR		(1 << SPI_SR_CRCERR)
#define SPI_FLAG_MODF		(1 << SPI_SR_MODF)
#define SPI_FLAG_OVR		(1 << SPI_SR_OVR)
#define SPI_FLAG_BSY		(1 << SPI_SR_BSY)
#define SPI_FLAG_FRE		(1 << SPI_SR_FRE)




/* *****************************************************************************************
 *                               APIs supported by this driver                             *
 *******************************************************************************************/

/*
 *  Peripheral clock setup
 */


void SPI_PeriClockControl(SPIx_TypeDef *pSPIx, u8 EnorDi);

/*
 *  Init & DeInit
 */

void SPI_Init(SPIx_Handle_t *pSPIx_Handle);
void SPI_DeInit(SPIx_TypeDef* pSPIx);        /*!< By this we will get the base address of the respective SPI port to be reset >*/



/*
 *  Data Send & Recieve
 */

void SPI_SendData(SPIx_TypeDef* pSPIx, u8* pTxBuffer, u32 Len);
void SPI_RecieveData(SPIx_TypeDef* pSPIx, u8* pRxBuffer, u32 Len);



u8 SPI_SendDataIT(SPIx_Handle_t* pSPIx_Handle, u8* pTxBuffer, u32 Len);
u8 SPI_RecieveDataIT(SPIx_Handle_t* pSPIx_Handle, u8* pRxBuffer, u32 Len);



/*
 *  IRQ Configuration and ISR handling
 */

void SPI_IRQEnOrDi(u8 IRQNumber, u8 EnorDi);
void SPI_IRQPriorityConfig(u8 IRQNumber, u8 IRQPriority);
void SPI_ISRHandling(SPIx_Handle_t* pSPIx_Handle);


/*
 *  Other peripheral control APIs
 */

u8 SPI_GetFlagStatus(SPIx_TypeDef *pSPIx, u32 FlagName);
void SPI_SSIConfig(SPIx_TypeDef* pSPIx, u8 EnorDi);
void SPI_SSOEConfig(SPIx_TypeDef* pSPIx, u8 EnorDi);
void SPI_PeripheralControl(SPIx_TypeDef *pSPIx, u8 EnorDi);



void SPI_ApplicationCallBack(SPIx_Handle_t* pSPIx_Handle, u8 EventName);

#endif /* INC_SPI_DRIVER_H_ */
