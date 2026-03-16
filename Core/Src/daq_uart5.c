#include <daq_uart_drivers.h>
#include <stdint.h>
#include <stdio.h>
#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_uart.h"
#include "system_stm32h7xx.h"

void dac_uart5_Init()
{
	UART_HandleTypeDef huart5;
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	huart5.Instance = UART5;



	// Ensure the UART is disabled before configuration
	UART_DISABLE(&huart5);

	__HAL_RCC_USART1_CLK_ENABLE();





	/**
	 * USART5 GPIO Configuration
	 * PC12    ------> USAR5_TX
	 * PD2    ------> USART5_RX
	 */

	// Configure the UART GPIO RX pin
	/* Peripheral clock enable */
	__HAL_RCC_GPIOC_CLK_ENABLE();

	GPIO_InitStruct.Pin = GPIO_PIN_12;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF8_UART5;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

	__HAL_RCC_GPIOD_CLK_ENABLE();
	// Configure the UART GPIO RX pin
	GPIO_InitStruct.Pin = GPIO_PIN_2;
	GPIO_InitStruct.Alternate = GPIO_AF8_UART5;
	HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

	// Assuming a PCLK of 100 MHz and desired baud rate of 115200:
	// BRR = (PCLK / BaudRate) = (100000000 / 115200) = 868
	// Set the BRR register to configure the baud rate
	WRITE_REG(*(volatile uint32_t *)UART5_BRR_ADDR, 868);

	// Configure word length to 8 bits, enable FIFO, TX and RX mode
	// Setting the word length to 8-bit, enabling FIFO, and enabling TX and RX mode
	WRITE_REG(huart5.Instance->CR1,
			(USART_CR1_TE |      // Transmitter Enable
					USART_CR1_RE |      // Receiver Enable
					USART_CR1_FIFOEN |  // FIFO Enable
					USART_CR1_M0));     // Word length 8 bits (M0 = 0)

	// Configure full duplex mode (default), parity (none), stop bits (1)
	// No specific bits need to be set for full duplex as it's the default mode.

	// Parity and stop bits configuration if necessary:
	WRITE_REG(huart5.Instance->CR2, 0x00000000); // Default configuration: 1 stop bit, no parity

	// Enable the UART peripheral
	UART_ENABLE(&huart5);


	// Transmit data over UART5
	    char data[] = "Hello, UART5!";
	    UART5_Transmit(data);


	}


