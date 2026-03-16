#ifndef INC_DAC_SPI_COMM_H_
#define INC_DAC_SPI_COMM_H_
/* Private Includes */
#include "stm32h7xx_hal_spi.h"
// Clear the SPI EOT pending flag.
#define SPI_CLEAR_EOTFLAG(__HANDLE__) SET_BIT((__HANDLE__).Instance->IFCR , SPI_IFCR_EOTC)

// Disable the SPI peripheral
#define SPI_DISABLE(__HANDLE__) CLEAR_BIT((__HANDLE__).Instance->CR1 , SPI_CR1_SPE)

//Clear the SPI OVR pending flag.
#define SPI_CLEAR_OVRFLAG(__HANDLE__) SET_BIT((__HANDLE__).Instance->IFCR , SPI_IFCR_OVRC)

//Clear the SPI UDR pending flag.
#define SPI_CLEAR_UDRFLAG(__HANDLE__) SET_BIT((__HANDLE__).Instance->IFCR , SPI_IFCR_UDRC)

//Clear the SPI UDR pending flag.
#define SPI_CLEAR_TXTFFLAG(__HANDLE__) SET_BIT((__HANDLE__).Instance->IFCR , SPI_IFCR_TXTFC)

// Disable the specified SPI interrupts.
/* SPI_IT_RXP    : Rx-Packet available interrupt
 SPI_IT_TXP    : Tx-Packet space available interrupt
 SPI_IT_DXP    : Duplex Packet interrupt
 SPI_IT_EOT    : End of transfer interrupt
 SPI_IT_UDR    : Underrun interrupt
 SPI_IT_OVR    : Overrun  interrupt
 SPI_IT_ERR    : Error interrupt
 */
#define SPI_DISABLE_IT(__HANDLE__, __INTERRUPT__)  ((__HANDLE__).Instance->IER &= (~(__INTERRUPT__)))

#define SPI_FLAG_UDR                    SPI_SR_UDR     // SPI Error flag  : Underrun flag
#define SPI_FLAG_OVR                    SPI_SR_OVR     // SPI Error flag  : Overrun flag

#define SPI_ERROR_UDR                             (0x00000080UL)    //Underrun error
#define SPI_ERROR_OVR                             (0x00000004UL)   // OVR error

#define CPOL 0 //  CPOL
#define CPHA 1 //  CPHA
//#define SPI_CR1_SPE_Pos 0 // serial peripheral enabled o bit to set
//#define SPI_CR1_SSI_Pos 12 // 12 bit to set for slave select

#define SPI_CR2_DS_Pos 0XFFFF
#define SPI_CR2_SSM_Pos 26 //software management system of s signal input 26 bit to set

#define SPI2_CR1              ((SPI_TypeDef *) 40003800)
#define SPI2_CR2              ((SPI_TypeDef *) 4000380C)

#define SSM 1 // Software slave management enabled

void stm32_spi_init();
void start_dac_conversion(uint8_t chnum ,uint16_t data);
void load_dac(uint8_t enable);
uint8_t DAC_SPI_Transmit(uint32_t* data, uint16_t size);
uint8_t DAC_SPI_Receive(uint8_t* buffer, uint16_t size);
//void SPI_Closetransfer(SPI_HandleTypeDef hspi);
HAL_StatusTypeDef TP_SPI_TransmitReceive(SPI_HandleTypeDef *hspi, const uint8_t *pTxData, uint8_t *pRxData,uint16_t Size, uint32_t Timeout);

HAL_StatusTypeDef SPI_WaitOnFlagUntilTimeout(const SPI_HandleTypeDef *hspi, uint32_t Flag, FlagStatus Status,
                                                    uint32_t Timeout, uint32_t Tickstart);
void SPI_CloseTransfer(SPI_HandleTypeDef *hspi);
#endif /* INC_DAC_SPI_COMM_H_ */
