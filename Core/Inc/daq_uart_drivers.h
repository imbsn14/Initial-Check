#ifndef INC_DAQ_UART_DRIVERS_H_
#define INC_DAQ_UART_DRIVERS_H_

// Function to write to a specific register
#define WRITE_REG(REG, VAL) ((REG) = (VAL))

// Base address of UART5
#define UART5_BASE_ADDR 0x40005000U

// Offset for BRR register
#define USART_BRR_OFFSET 0x0CU

// Complete address for UART5 BRR register
#define UART5_BRR_ADDR (UART5_BASE_ADDR + USART_BRR_OFFSET)

// Disable UART
#define UART_DISABLE(__HANDLE__)                  ((__HANDLE__)->Instance->CR1 &= ~USART_CR1_UE)

//Enable UART
#define UART_ENABLE(__HANDLE__)                   ((__HANDLE__)->Instance->CR1 |= USART_CR1_UE)


void UART5_Transmit(char *data);



#endif /* INC_DAQ_UART_DRIVERS_H_ */
