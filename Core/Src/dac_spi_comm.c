#include <stdint.h>
#include <stdio.h>
#include "stm32h7xx_hal.h"
#include "dac81416.h"
#include "board.h"
#include "dac_spi_comm.h"
#include "stm32h7xx_hal_gpio.h"
#include <main.h>
SPI_HandleTypeDef hspi; // Got Undefined reference error because of extern so i remove extern keyword.


void stm32_spi_init()
{

    GPIO_InitTypeDef GPIO_InitStruct = {0};

	  hspi.Instance = SPI4;
	  hspi.Init.Mode = SPI_MODE_MASTER;
	  hspi.Init.Direction = SPI_DIRECTION_2LINES;
	  hspi.Init.DataSize = SPI_DATASIZE_24BIT;
	  hspi.Init.CLKPolarity = SPI_POLARITY_LOW;
	  hspi.Init.CLKPhase = SPI_PHASE_2EDGE;
	  hspi.Init.NSS = SPI_NSS_SOFT;
	  hspi.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
	  hspi.Init.FirstBit = SPI_FIRSTBIT_MSB;
	  hspi.Init.TIMode = SPI_TIMODE_DISABLE;
	  hspi.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	  hspi.Init.CRCPolynomial = 0x0;
	  hspi.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
	  hspi.Init.NSSPolarity = SPI_NSS_POLARITY_LOW;
	  hspi.Init.FifoThreshold = SPI_FIFO_THRESHOLD_01DATA;
	  hspi.Init.TxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
	  hspi.Init.RxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
	  hspi.Init.MasterSSIdleness = SPI_MASTER_SS_IDLENESS_00CYCLE;
	  hspi.Init.MasterInterDataIdleness = SPI_MASTER_INTERDATA_IDLENESS_00CYCLE;
	  hspi.Init.MasterReceiverAutoSusp = SPI_MASTER_RX_AUTOSUSP_DISABLE;
	  hspi.Init.MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_DISABLE;
	  hspi.Init.IOSwap = SPI_IO_SWAP_DISABLE;

     //SPI4_GPIO_INIT


	/*Configure GPIO pin : PE2 */
	    GPIO_InitStruct.Pin = GPIO_PIN_2;
	    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	    GPIO_InitStruct.Pull = GPIO_NOPULL;
	    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	    GPIO_InitStruct.Alternate = GPIO_AF5_SPI4;
	    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

	    /*Configure GPIO pin : PE4 */ // NSS or CS
	    GPIO_InitStruct.Pin = GPIO_PIN_4;
	    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	    GPIO_InitStruct.Pull = GPIO_NOPULL;
	    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	    GPIO_InitStruct.Alternate = GPIO_AF5_SPI4;
	    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

	    /*Configure GPIO pin : PE5 */ // MISO
	    GPIO_InitStruct.Pin = GPIO_PIN_5;
	    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	    GPIO_InitStruct.Pull = GPIO_NOPULL;
	    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	    GPIO_InitStruct.Alternate = GPIO_AF5_SPI4;
	    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

	    /*Configure GPIO pin : PE6 */ // MOSI
	    GPIO_InitStruct.Pin = GPIO_PIN_6;
	    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	    GPIO_InitStruct.Pull = GPIO_NOPULL;
	    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	    GPIO_InitStruct.Alternate = GPIO_AF5_SPI4;
	    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

	//cfg1 CONFIGURATION:
	// DSIZE - 10111, FIFO threshold = 0000,
	  // set the data size as 24 bits for transactions without crc
	  WRITE_REG(hspi.Instance->CFG1, 0x00000017);
    //MASTER BAUDRATE 0000
	  //CRC ENABLE
#undef DAC_SPI_CRC_EN

#ifdef DAC_SPI_CRC_EN
	  // enable CRC, the CRCSIZE is 8 bits and data size is 32
	 WRITE_REG(hspi.Instance->CFG1, 0x0027001F);
#else
	 WRITE_REG(hspi.Instance->CFG1, 0x00000017);
#endif

	 // SSOE is enabled for master mode,
	 // CPHA is set 1
	 // Enable Master mode
	 WRITE_REG(hspi.Instance->CFG2, 0x21400000);

	 //set the spi_CR1 register
	 WRITE_REG(hspi.Instance->CR1, 0x00000001);

	 //set the spi_CR2 register
	 WRITE_REG(hspi.Instance->CR2, 0x00000000);



}

HAL_StatusTypeDef SPI_WaitOnFlagUntilTimeout(const SPI_HandleTypeDef *hspi, uint32_t Flag, FlagStatus Status,
                                                    uint32_t Timeout, uint32_t Tickstart)
{
  /* Wait until flag is set */
  while ((__HAL_SPI_GET_FLAG(hspi, Flag) ? SET : RESET) == Status)
  {
    /* Check for the Timeout */
    if ((((HAL_GetTick() - Tickstart) >=  Timeout) && (Timeout != HAL_MAX_DELAY)) || (Timeout == 0U))
    {
      return HAL_TIMEOUT;
    }
  }
  return HAL_OK;
}

void SPI_CloseTransfer(SPI_HandleTypeDef *hspi)
{
  uint32_t itflag = hspi->Instance->SR;

  __HAL_SPI_CLEAR_EOTFLAG(hspi);
  __HAL_SPI_CLEAR_TXTFFLAG(hspi);

  /* Disable SPI peripheral */
  __HAL_SPI_DISABLE(hspi);

  /* Disable ITs */
  __HAL_SPI_DISABLE_IT(hspi, (SPI_IT_EOT | SPI_IT_TXP | SPI_IT_RXP | SPI_IT_DXP | SPI_IT_UDR | SPI_IT_OVR | \
                              SPI_IT_FRE | SPI_IT_MODF));

  /* Disable Tx DMA Request */
  CLEAR_BIT(hspi->Instance->CFG1, SPI_CFG1_TXDMAEN | SPI_CFG1_RXDMAEN);

  /* Report UnderRun error for non RX Only communication */
  if (hspi->State != HAL_SPI_STATE_BUSY_RX)
  {
    if ((itflag & SPI_FLAG_UDR) != 0UL)
    {
      SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_UDR);
      __HAL_SPI_CLEAR_UDRFLAG(hspi);
    }
  }

  /* Report OverRun error for non TX Only communication */
  if (hspi->State != HAL_SPI_STATE_BUSY_TX)
  {
    if ((itflag & SPI_FLAG_OVR) != 0UL)
    {
      SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_OVR);
      __HAL_SPI_CLEAR_OVRFLAG(hspi);
    }

#if (USE_SPI_CRC != 0UL)
    /* Check if CRC error occurred */
    if (hspi->Init.CRCCalculation == SPI_CRCCALCULATION_ENABLE)
    {
      if ((itflag & SPI_FLAG_CRCERR) != 0UL)
      {
        SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_CRC);
        __HAL_SPI_CLEAR_CRCERRFLAG(hspi);
      }
    }
#endif /* USE_SPI_CRC */
  }

  /* SPI Mode Fault error interrupt occurred -------------------------------*/
  if ((itflag & SPI_FLAG_MODF) != 0UL)
  {
    SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_MODF);
    __HAL_SPI_CLEAR_MODFFLAG(hspi);
  }

  /* SPI Frame error interrupt occurred ------------------------------------*/
  if ((itflag & SPI_FLAG_FRE) != 0UL)
  {
    SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_FRE);
    __HAL_SPI_CLEAR_FREFLAG(hspi);
  }

  hspi->TxXferCount = (uint16_t)0UL;
  hspi->RxXferCount = (uint16_t)0UL;
}

//DAC write for conversion

void start_dac_conversion(uint8_t chnum ,uint16_t data)
{
	uint8_t setTrigger=1;

	DAC81416_write_register(DAC0_REG + (chnum - 1),data);

	//CHANNEL should be enabled writing 0 to DAC power down bit

	//uint16_t  currentvalue;

	//currentvalue = DAC81416_read_register(DACPWDWN_REG);

	//currentvalue &= ~(0x01<<chnum);

	//DAC81416_write_register(DACPWDWN_REG ,currentvalue);

	//load_dac(setTrigger);

}

/* set the LDAC bit in trigger register to start the conversion
 *
 */
void load_dac(uint8_t enable)
{
	uint16_t regvalue;

	regvalue = DAC81416_read_register(TRIGGER_REG);
	if (enable)
	{
		regvalue |=  DAC81416_LOAD_DAC ;
	}
	else
	{
		regvalue &= ~( DAC81416_LOAD_DAC);
	}
	DAC81416_write_register(TRIGGER_REG, regvalue);
}

uint8_t DAC_SPI_Transmit(uint32_t* data, uint16_t size)
{
	//SPI_HandleTypeDef hspi;
	uint32_t timeout=0;
	uint32_t regVal;
	uint32_t eot_flag=0;

	hspi.Instance = SPI4;

	DAC_SPI_ENABLE();
    /* Set the number of data at current transfer */
     MODIFY_REG(hspi.Instance->CR2, SPI_CR2_TSIZE, size);


     // send from there 4 bytes with size set as 1, SPI will send 24 bits because
     // data size is 24



     //  Enable SPI Peripheral
     regVal = READ_REG(hspi.Instance->CR1);
     regVal |= (SPI_CR1_SPE|SPI_CR1_CSTART);

     WRITE_REG(hspi.Instance->CR1, regVal);

     *((__IO uint32_t *)&hspi.Instance->TXDR) = *((const uint32_t *)data) & 0x00FFFFFF;

     // wait until either timeout or EOT bit is set
     while (!eot_flag)
     {
    	 timeout++;
    	  // introduce a delay of 1 microsecond
    	 eot_flag = READ_REG(hspi.Instance->SR) & SPI_SR_EOT;

    	 if (timeout > DAC_SPI_MAX_TIMEOUT)
     	 	 break;
     }

    //HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_SET); // Set CS high

    // spi close transfer
    SPI_Closetransfer(hspi);

   // HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_RESET); // Set CS lOW
    if (eot_flag) return COMM_OK;



    return COMM_TIMEOUT;
}


HAL_StatusTypeDef TP_SPI_TransmitReceive(SPI_HandleTypeDef *hspi, const uint8_t *pTxData, uint8_t *pRxData,uint16_t Size, uint32_t Timeout)
{
	uint16_t   initial_TxXferCount =  Size;
	uint16_t   initial_RxXferCount = Size;
	hspi->pTxBuffPtr = pTxData;
	hspi->pRxBuffPtr = pRxData;
	uint32_t   tickstart=0;
//	uint32_t   fifo_length;
	uint32_t   temp_sr_reg;
	uint16_t   init_max_data_in_fifo;
	init_max_data_in_fifo = (((uint16_t)(hspi->Init.FifoThreshold >> 5U) + 1U));
	tickstart = HAL_GetTick();

	/* Set Full-Duplex mode */
	SPI_2LINES(hspi);

	/* Set the number of data at current transfer */
	MODIFY_REG(hspi->Instance->CR2, SPI_CR2_TSIZE, Size);
	__HAL_SPI_ENABLE(hspi);
	SET_BIT(hspi->Instance->CR1, SPI_CR1_CSTART);  //Master transfer start

	while ((initial_TxXferCount > 0UL) || (initial_RxXferCount > 0UL))
	    {
	      /* Check the TXP flag */
	      if ((__HAL_SPI_GET_FLAG(hspi, SPI_FLAG_TXP)) && (initial_TxXferCount > 0UL))
	      {
	        *((__IO uint8_t *)&hspi->Instance->TXDR) = *((const uint8_t *)hspi->pTxBuffPtr);
	        hspi->pTxBuffPtr += sizeof(uint8_t);
	        initial_TxXferCount--;
	      }

	      /* Evaluate state of SR register */
	      temp_sr_reg = hspi->Instance->SR;

	      if (initial_RxXferCount > 0UL)
	      {
	        /* Check the RXP flag */
	        if (__HAL_SPI_GET_FLAG(hspi, SPI_FLAG_RXP))
	        {
	          *((uint8_t *)hspi->pRxBuffPtr) = *((__IO uint8_t *)&hspi->Instance->RXDR);
	          hspi->pRxBuffPtr += sizeof(uint8_t);
	          initial_RxXferCount--;
	        }
	        /* Check RXWNE flag if RXP cannot be reached */
	        else if ((initial_RxXferCount < init_max_data_in_fifo) && ((temp_sr_reg & SPI_SR_RXWNE_Msk) != 0UL))
	        {
	          *((uint8_t *)hspi->pRxBuffPtr) = *((__IO uint8_t *)&hspi->Instance->RXDR);
	          hspi->pRxBuffPtr += sizeof(uint8_t);
	          *((uint8_t *)hspi->pRxBuffPtr) = *((__IO uint8_t *)&hspi->Instance->RXDR);
	          hspi->pRxBuffPtr += sizeof(uint8_t);
	          *((uint8_t *)hspi->pRxBuffPtr) = *((__IO uint8_t *)&hspi->Instance->RXDR);
	          hspi->pRxBuffPtr += sizeof(uint8_t);
	          *((uint8_t *)hspi->pRxBuffPtr) = *((__IO uint8_t *)&hspi->Instance->RXDR);
	          hspi->pRxBuffPtr += sizeof(uint8_t);
	          hspi->RxXferCount -= (uint16_t)4UL;
	          initial_RxXferCount = hspi->RxXferCount;
	        }
	        /* Check RXPLVL flags when RXWNE cannot be reached */
	        else if ((initial_RxXferCount < 4UL) && ((temp_sr_reg & SPI_SR_RXPLVL_Msk) != 0UL))
	        {
	          *((uint8_t *)hspi->pRxBuffPtr) = *((__IO uint8_t *)&hspi->Instance->RXDR);
	          hspi->pRxBuffPtr += sizeof(uint8_t);
	          hspi->RxXferCount--;
	          initial_RxXferCount = hspi->RxXferCount;
	        }
	        else
	        {
	          /* Timeout management */
	          if ((((HAL_GetTick() - tickstart) >=  Timeout) && (Timeout != HAL_MAX_DELAY)) || (Timeout == 0U))
	          {
	            /* Call standard close procedure with error check */
	            SPI_CloseTransfer(hspi);

	            SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_TIMEOUT);
	            hspi->State = HAL_SPI_STATE_READY;

	            /* Unlock the process */
	            __HAL_UNLOCK(hspi);

	            return HAL_TIMEOUT;
	          }
	        }
	      }
	    }

	  /* Wait for Tx/Rx (and CRC) data to be sent/received */
	  if (SPI_WaitOnFlagUntilTimeout(hspi, SPI_FLAG_EOT, RESET, Timeout, tickstart) != HAL_OK)
	  {
	    SET_BIT(hspi->ErrorCode, HAL_SPI_ERROR_FLAG);
	  }

	  /* Call standard close procedure with error check */
	  SPI_CloseTransfer(hspi);

	  hspi->State = HAL_SPI_STATE_READY;

	  /* Unlock the process */
	  __HAL_UNLOCK(hspi);

	  if (hspi->ErrorCode != HAL_SPI_ERROR_NONE)
	  {
	    return HAL_ERROR;
	  }
	  else
	  {
	    return HAL_OK;
	  }
}


uint8_t DAC_SPI_Receive(uint8_t* buffer, uint16_t size)
{
	//SPI_HandleTypeDef hspi;
	uint32_t regVal;
	uint32_t rxp_flag =0;
	 uint32_t temp_sr_reg;


	hspi.Instance = SPI4;
	DAC_SPI_ENABLE();

    //HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_RESET); // Set CS low

    /* Set the number of data at current transfer */
     MODIFY_REG(hspi.Instance->CR2, SPI_CR2_TSIZE, size);

         // Enable SPI Peripheral
              regVal = READ_REG(hspi.Instance->CR1);
              regVal |= (SPI_CR1_SPE|SPI_CR1_CSTART);
              WRITE_REG(hspi.Instance->CR1, regVal);

              temp_sr_reg =READ_REG(hspi.Instance->SR);

              //status checking for to receive the data
              rxp_flag = READ_REG(hspi.Instance->SR) & SPI_SR_RXP;

              if (rxp_flag)
              {
            	  *(uint8_t *)buffer = *((__IO uint8_t *)&hspi.Instance->RXDR);
            	   buffer += sizeof(uint8_t);
            	   size--;

            	   *(uint8_t *)buffer = *((__IO uint8_t *)&hspi.Instance->RXDR);
            	   buffer += sizeof(uint8_t);
            	    size--;

            	   *(uint8_t *)buffer = *((__IO uint8_t *)&hspi.Instance->RXDR);
            	     buffer += sizeof(uint8_t);
            	     size--;

               }

              else if ((size > 0) && ((temp_sr_reg & SPI_SR_RXWNE_Msk) != 0UL))

		     {

                *(uint8_t *)buffer = *((__IO uint8_t *)&hspi.Instance->RXDR);
                buffer += sizeof(uint8_t);
                size--;

                *(uint8_t *)buffer = *((__IO uint8_t *)&hspi.Instance->RXDR);
                buffer += sizeof(uint8_t);
                size--;

                *(uint8_t *)buffer = *((__IO uint8_t *)&hspi.Instance->RXDR);
                buffer += sizeof(uint8_t);
                size--;

                *(uint8_t *)buffer = *((__IO uint8_t *)&hspi.Instance->RXDR);
                buffer += sizeof(uint8_t);
                size--;

              }
              else
              {
            	  //we are checking RXPLV = 0
              }

              //spi close transfer
                 SPI_Closetransfer(hspi);
       return COMM_OK;
}

void DAC_SPI_ENABLE()
{
	uint32_t regVal;
	SPI_HandleTypeDef hspi;

	//TO SPI ENABLE SCK SHOULD be LOW
	HAL_GPIO_WritePin( SPI4_NSS_GPIO_Port, SPI4_NSS_Pin,GPIO_PIN_RESET); // chip select



/***		 //  Configure SPI_CR1 Register -- move this to init
		 SPI2_CR1 = (CPOL << SPI_CR1_CPOL_Pos) | (CPHA << SPI_CR1_CPHA_Pos);

		 //  Configure SPI_CR2 Register
		 SPI2_CR2 = (DS << SPI_CR2_DS_Pos);


***/


		 //  Configure SPI_CFG1 and SPI_CFG2 Registers
		// SPI_CFG1 = (BaudRatePrescaler << SPI_CFG1_BR_Pos) ;
		 ///SPI_CFG2 = (MasterSlaveMode << SPI_CFG2_MSTR_Pos) ;

		 //  Enable SPI Peripheral
		regVal = READ_REG(hspi.Instance->CR1);
		 regVal |= (0x01 << SPI_CR1_SPE);
		WRITE_REG(hspi.Instance->CR1, regVal);


		/* steps to transmit
		 * 1. WRITE_REG(hspi.Instance->TXDR, txData[2];)
		 * 2 set CSTART bit
		 * 3. enable SPI
		 */
}
#ifdef HAL
 void SPI_Closetransfer(SPI_HandleTypeDef hspi)
{
	uint32_t itflag = hspi.Instance->SR;

	SPI_CLEAR_EOTFLAG(hspi);
	SPI_CLEAR_TXTFFLAG(hspi);

	/* Disable SPI peripheral */
	  SPI_DISABLE(hspi);

	  /* Disable ITs */
	    SPI_DISABLE_IT(hspi, (SPI_IT_EOT | SPI_IT_TXP | SPI_IT_RXP | SPI_IT_DXP | SPI_IT_UDR |\
	    		              SPI_IT_OVR | SPI_IT_ERR));

	  /* Report UnderRun error for non RX Only communication */

	      if ((itflag & SPI_FLAG_UDR) != 0UL)
	      {
	        SET_BIT(hspi.ErrorCode, SPI_ERROR_UDR);

	        SPI_CLEAR_UDRFLAG(hspi);
	      }


	    /* Report OverRun error for non TX Only communication */

	      if ((itflag & SPI_FLAG_OVR) != 0UL)
	      {
	        SET_BIT(hspi.ErrorCode, SPI_ERROR_OVR);

	        SPI_CLEAR_OVRFLAG(hspi);
	      }


}
#endif

















