#include "main.h"
#include "stm32h7xx_hal_gpio_ex.h"
#include "stm32h7xx_hal_gpio.h"
#include "stm32h7xx_hal_uart.h"

#define DEBUG_INFO		1
#define DEBUG_WARNING	2
#define DEBUG_ERROR		3
extern uint32_t uartFlag;
extern UART_HandleTypeDef huart7;
extern UART_HandleTypeDef huart5;

uint16_t read_daqRs485(uint8_t channel);
uint8_t UartInterruptFlag = 0;
uint16_t weight;
unsigned char response[50] = {0};
uint32_t start_tick, elapsed_time;

void initUartRs485()
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	/* Initiallizing GPIO for UART7 */
	//Enabling the GPIO Clock for U7.
	__HAL_RCC_GPIOF_CLK_ENABLE();

	/* Enabling pins for U7 TX and RX */
	GPIO_InitStruct.Pin = GPIO_PIN_6 | GPIO_PIN_7;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;  /* Alternate function, Push-Pull */
	GPIO_InitStruct.Pull = GPIO_NOPULL;      /* No internal pull-up/down resistors */
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF11_UART7;/*Alternate Function Mapping for UART7*/

	/* HAL_GPIO_Init(GPIOF,&GPIO_InitStruct); */

	/* This is for Direction Enable */
	GPIO_InitStruct.Pin = GPIO_PIN_8;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	/* HAL_GPIO_Init(GPIOF,&GPIO_InitStruct); */

	/* This is for Slew rate Configuration */
	GPIO_InitStruct.Pin = GPIO_PIN_9;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	HAL_GPIO_Init(GPIOF,&GPIO_InitStruct);

}

void UART7_Init(void)
{


    /* Initialize UART7 */
    huart7.Instance = UART7;
    huart7.Init.BaudRate = 9600;               // Set the baud rate
    huart7.Init.WordLength = UART_WORDLENGTH_8B; // 8 data bits
    huart7.Init.StopBits = UART_STOPBITS_1;    // 1 stop bit
    huart7.Init.Parity = UART_PARITY_NONE;     // No parity
    huart7.Init.Mode = UART_MODE_TX_RX;        // Enable transmitter and receiver
    huart7.Init.HwFlowCtl = UART_HWCONTROL_NONE; // No hardware flow control
    huart7.Init.OverSampling = UART_OVERSAMPLING_16; // Oversampling by 16

    if (HAL_UART_Init(&huart7) != HAL_OK)
    {
        // Initialization Error
        Error_Handler();
    }
}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == UART7)
	{  /* Check if it's UART7 interrupt */
		// Handle the received data in rxBuffer
		uartFlag = 1;  // Set a flag to process the data in the main loop
	}
}

uint16_t calculate_crc(uint8_t *data, uint8_t length)
{
	/* Initialize CRC register to 0xFFFF */
	uint16_t crc = 0xFFFF;

    for (uint8_t i = 0; i < length; i++)
    {
    	/* Step 2: XOR with each byte of the message */
    	crc ^= data[i];

        for (uint8_t j = 0; j < 8; j++)
        {
        	/*  Step 3 & 4: Shift 8 times */
            if (crc & 0x0001)
            {
                crc >>= 1;
                crc ^= 0xA001;  // XOR with polynomial if LSB is 1
            }
            else
            {
                crc >>= 1;
            }
        }
    }
    return crc;  // Return the final CRC value
}

uint16_t read_daqRs485(uint8_t channel)
{
	//start_tick = HAL_GetTick();
	int16_t weightKg = 0;
	//char sendCmd[8] = {0x01, 0x03, 0x03, 0xe8, 0x00, 0x02, 0x00, 0x00};
	unsigned char request[8];
	unsigned char response[9] = {0};
	request[0]= channel;
	request[1]= 0x03;
	request[2]= 0x03;
	request[3]= 0xe8;
	request[4]= 0x00;
	request[5]= 0x02;
	uint16_t crc_req = calculate_crc(request,6);
	request[6]= crc_req ; //crc16
	request[7]= crc_req  >> 8 ; //crc16

	/* Enabling the Direction Enable Pin */
	huart7.Instance->CR1 &= ~USART_CR1_UE;          /*Disabling uart7*/
	HAL_GPIO_WritePin(GPIOF,GPIO_PIN_9,GPIO_PIN_SET);
	HAL_Delay(1);
	huart7.Instance->CR1 |= USART_CR1_UE;  			/*Enabling uart7*/

	/* After that we're transmitting the Data with Id and CRC */
	HAL_UART_Transmit(&huart7,request,8,1000);

//	HAL_Delay(5000);
	/* We have to ensure Delay before setting the Direction enable as Low */
	/* Low the Direction Enable pin before receive through the Interrupt */

	huart7.Instance->CR1 &= ~USART_CR1_UE;          //disabling uart7
	HAL_GPIO_WritePin(GPIOF,GPIO_PIN_9,GPIO_PIN_RESET);
	HAL_Delay(1);  /*Previously commented*/
	huart7.Instance->CR1 |= USART_CR1_UE;  //enabling uart7

	HAL_UART_Receive(&huart7, response, 9, 180);   //maximum time taken is 160ms if it is not came after 160ms it won't come

	weightKg = response[4];
	weightKg = weightKg | ((short)response[3] << 8);

	return weightKg;
}
