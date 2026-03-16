#include <stdint.h>
#include <stdio.h>
#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_spi.h"
#include "dac81416.h"
#include "board.h"
#include "dac_spi_comm.h"
#include "main.h"
// Define the SPI timeout value
#define DAC81416_SPI_TIMEOUT 1000
#define HAL_DRIVER 1
extern SPI_HandleTypeDef hspi4;


void DAC81416_init()
{
	 // modified based on discussion with Akshay
#undef DAC_SPI_CRC_EN
#ifdef DAC_SPI_CRC_EN
	// write 0x0A14 to SPI config register
	dac81416_spi_cfg_value =  0x0A14;
#else
	// write 0x0804 to SPI config register
	//dac81416_spi_cfg_value =  0x0804;
	dac81416_spi_cfg_value =  0x0884;
#endif
	// enable ALMOUT error, ALMOUT busy indication and TEMPOUT error
	// do not disturb bit 7 reserved set as 1
	// set SDO pin to operational mode
	//dac81416_spi_cfg_value = 0x0E84;

	 GPIO_InitTypeDef GPIO_InitStruct = {0};

	 /*Configure GPIO pin : PC3_C (ADC3_INP1) */
	     GPIO_InitStruct.Pin = GPIO_PIN_3;
	     GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
	     GPIO_InitStruct.Pull = GPIO_NOPULL;
	     HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

#if 0 // commented based on discussion with Akshay
	     /*Configure GPIO pin : PC4 (ADC1_INP4) */
	     GPIO_InitStruct.Pin = GPIO_PIN_4;
	     GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
	     GPIO_InitStruct.Pull = GPIO_NOPULL;
	     HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
#endif

	DAC81416_write_register(NOP_REG ,0x0001);
	DAC81416_write_register(SPICONFIG_REG, dac81416_spi_cfg_value);

	//Disbling differential mode and internal resistance is powered down
	//DAC81416_write_register(GENCONFIG_REG ,0x7f00);

	//broadcast config disabled
	DAC81416_write_register(BRDCONFIG_REG ,0x0000);


	//let the o/p of DAC be controlled synchronously based on SW control
	DAC81416_write_register(SYNCCONFIG_REG ,0x0000);

	//Disable  the toggle mode
	DAC81416_write_register(TOGGCONFIG0_REG ,0x0000);
	DAC81416_write_register(TOGGCONFIG1_REG ,0x0000);

	 //output Ranges  0 to 10 volts for all 16 channels
	DAC81416_write_register(DACRANGE0_REG , 0x1111);
	DAC81416_write_register(DACRANGE1_REG , 0x1111);
	DAC81416_write_register(DACRANGE2_REG , 0x1111);
	DAC81416_write_register(DACRANGE3_REG , 0x1111);


	//this should be enabled after writing the DAC value to register
	// and before enabling LADC bit in TRIGGER register
	uint16_t Value = DAC81416_read_register(DACPWDWN_REG);
	DAC81416_write_register(DACPWDWN_REG , 0x0000);

}



//reading from DAC chip without CRC checking

uint16_t DAC81416_read_register(uint8_t regAddr)
{
    uint8_t txData[3];
    uint8_t rxData[3];
    uint8_t crc = 0,status = -1;
    uint16_t regValue = 0;

#ifdef HAL_DRIVER

    txData[0] = (regAddr & 0x7F) | 0x80; // MSB is 1 for READ operation
    txData[1] = 0x00; // Dummy byte
    txData[2] = 0x00; // Dummy byte

    HAL_GPIO_WritePin(SPI4_NSS_GPIO_Port,SPI4_NSS_Pin,SET);
    delay_ns(40);
    HAL_GPIO_WritePin(SPI4_NSS_GPIO_Port,SPI4_NSS_Pin,RESET);
    delay_ns(20);
    status = HAL_SPI_Transmit(&hspi4,(uint8_t*)txData, 3, 1000);  //transmitting command
    delay_ns(5);

    txData[0] = 0x83; // dummy
    txData[1] = 0x00; // Dummy byte
    txData[2] = 0x00; // Dummy byte

    HAL_GPIO_WritePin(SPI4_NSS_GPIO_Port,SPI4_NSS_Pin,SET);
    delay_ns(40);
    HAL_GPIO_WritePin(SPI4_NSS_GPIO_Port,SPI4_NSS_Pin,RESET);
    delay_ns(20);
    //  status = HAL_SPI_TransmitReceive(&hspi4, (uint8_t*)txData, rxData,3, 1);
    status = TP_SPI_TransmitReceive(&hspi4, (uint8_t*)txData, rxData,3, 1); //OUR DRIVER CODE FOR TransmitReceive
    delay_ns(5);

    HAL_GPIO_WritePin(SPI4_NSS_GPIO_Port,SPI4_NSS_Pin,SET);

    regValue = (rxData[1] << 8) | rxData[2];

#else
    // Transmit  the data
    if (DAC_SPI_Transmit(txData,3) == COMM_OK)
    {
    	//check if need delay here
    	if(DAC_SPI_Receive(rxData,3)==COMM_OK)
        // Combine the received bytes into the register value
    		//from datasheet ( bits 23-8 represents DO[15:0] Readback data requested on previous access cycl)
        regValue = (rxData[2] << 8) | rxData[1];

         crc = rxData[0];
    }
#endif
    return regValue;
}

uint8_t DAC81416_write_register(uint8_t regAddr, uint16_t regValue)
{
    uint8_t txData[3]={0};
    //uint8_t rxData[4]; // To receive the acknowledgment and CRC
    uint8_t  status = -1;

    // Prepare the write command
    txData[0] = regAddr; // MSB is 0 for READ operation
    txData[1] = (uint8_t)(regValue >> 8);  // High byte of the value
    txData[2] = (uint8_t)(regValue & 0XFF); // Low byte of the value

    HAL_GPIO_WritePin(SPI4_NSS_GPIO_Port,SPI4_NSS_Pin,SET);
    delay_ns(40);
    HAL_GPIO_WritePin(SPI4_NSS_GPIO_Port,SPI4_NSS_Pin,RESET);
    delay_ns(20);
    status = HAL_SPI_Transmit(&hspi4,(uint8_t*)txData, 3, 1000);  //transmitting command
    delay_ns(5);
    HAL_GPIO_WritePin(SPI4_NSS_GPIO_Port,SPI4_NSS_Pin,SET);
    // Transmit the command and value

    if(status!= HAL_TIMEOUT && status!= HAL_BUSY && status!= HAL_ERROR)
    {
    	return 0;
    }
    return status;
}

uint16_t DAC81416_read_devid()
{
	uint16_t devid;

	// read from the device with nop command in the txfifo
	devid = DAC81416_read_register(DEVICEID_REG);

#ifdef DEBUG_ENABLED

	printf ("device id is ");

#endif
	return devid;

}

uint16_t DAC81416_get_status()
{
    uint16_t status;

    status = DAC81416_read_register(STATUS_REG);

	#ifdef DEBUG_ENABLED
		printf ("device id is ");
	#endif

		return status;
}

uint16_t DAC81416_streaming_mode(uint8_t enable)
{
	if (enable)
	{
		dac81416_spi_cfg_value |= DAC81416_STREAMING_MODE_ENABLE;
	}
	else
	{
		dac81416_spi_cfg_value &= ~(DAC81416_STREAMING_MODE_ENABLE);
	}
	DAC81416_write_register(SPICONFIG_REG, dac81416_spi_cfg_value);

	return 0;
}

