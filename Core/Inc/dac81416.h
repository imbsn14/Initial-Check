#ifndef INC_DAC81416_H_
#define INC_DAC81416_H_


/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal_def.h"

/* Include low level driver */

#include <stdint.h>

// Define the base address of the DAC's registers
//#define DAC_BASE_ADDRESS 0x40001700

// Define register addresses
#define NOP_REG                   0x00
#define DEVICEID_REG              0x01
#define STATUS_REG                0x02
#define SPICONFIG_REG             0x03
#define GENCONFIG_REG             0x04
#define BRDCONFIG_REG             0x05
#define SYNCCONFIG_REG            0x06
#define TOGGCONFIG0_REG           0x07
#define TOGGCONFIG1_REG           0x08
#define DACPWDWN_REG              0x09
#define DACRANGE0_REG             0x0A
#define DACRANGE1_REG             0x0B
#define DACRANGE2_REG             0x0C
#define DACRANGE3_REG             0x0D
#define TRIGGER_REG               0x0E
#define BRDCAST_REG               0x0F
#define DAC0_REG                  0x10
#define DAC1_REG                  0x11
#define DAC2_REG                  0x12
#define DAC3_REG                  0x13
#define DAC4_REG                  0x14
#define DAC5 _REG                 0x16
#define DAC7_REG                  0x17
#define DAC8_REG                  0x18
#define DAC9_REG                  0x19
#define DAC10_REG                 0x1A
#define DAC11_REG                 0x1B
#define DAC12_REG                 0x1C
#define DAC13_REG                 0x1D
#define DAC14_REG                 0x1E
#define DAC15_REG                 0x1F
#define OFFSET0_REG               0x20
#define OFFSET1_REG               0x21
#define OFFSET2_REG               0x22
#define OFFSET3_REG               0x23

#define CS_PIN GPIO_PIN_0
#define CS_GPIO_PORT GPIOI

#define DAC81416_STREAMING_MODE_ENABLE     0x0008
#define DAC81416_LOAD_DAC                  0x0010


// Function to read a register value

uint16_t DAC81416_read_register(uint8_t regAddr);

// Function to write a value to a register
uint8_t DAC81416_write_register(uint8_t regAddr, uint16_t regValue);

// Function to enable the DAC device based on its DEVICEID
void DAC_enable();

void DAC81416_init();
void delay_ns(int delay);

#endif /* INC_DAC81416_H_ */


