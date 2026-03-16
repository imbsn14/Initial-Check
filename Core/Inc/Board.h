#ifndef INC_BOARD_H
#define INC_BOARD_H

#include "stm32h7xx_hal.h"

#define TRUE 1
#define FALSE 0
#define COMM_OK 0
#define COMM_TIMEOUT -1

typedef unsigned short ushort;
typedef unsigned long ulong;

#define MAX_CHANNELS 16
#define DEBUG_ENABLED 0 //Debug enabled

// macros for DAC SPI interface
#define DAC_SPI_MAX_TIMEOUT  1000
#define DAC_SPI_CRC_EN 0 //CRC is disabled for testing


extern unsigned long PS_values[MAX_CHANNELS];

typedef struct {
    GPIO_TypeDef *portnum;
    int portpin;
} DAQ_portpin_t;

extern DAQ_portpin_t LC_PGA1_gain_pp[5];
extern DAQ_portpin_t LC_PGA1_error;
extern ushort LC_PGA1_gain_values[MAX_CHANNELS];
extern DAQ_portpin_t LC_PGA2_gain_pp[2];
extern ushort LC_PGA2_gain_values[MAX_CHANNELS];
extern DAQ_portpin_t LC_Mux[4];
extern DAQ_portpin_t LC_Mux_Enable;
extern DAQ_portpin_t LC_error_flag;

extern DAQ_portpin_t PS_Mux[4];
extern DAQ_portpin_t PS_Mux_Enable;
//extern DAQ_portpin_t PS_PGA_gain_pp[];
extern uint8_t PS_PGA_gain_values[MAX_CHANNELS];


extern DAQ_portpin_t DAC_SPI_NSS;
extern DAQ_portpin_t VI_en;
extern DAQ_portpin_t VI_error;
extern DAQ_portpin_t SP4T_A0;
extern DAQ_portpin_t SP4T_A1;
extern DAQ_portpin_t SP4T_en;

extern ulong LC_values[MAX_CHANNELS];
extern ushort DAC_values[MAX_CHANNELS];

extern uint16_t dac81416_spi_cfg_value ;

extern DAQ_portpin_t  DPDT_Enable;
extern DAQ_portpin_t  DPDT_Out_D;



#define ADC_MAX_VALUE		4095
#ifdef DEV_BOARD
	#define ADC_VREF		3.3
#else
	#define ADC_VREF		2.5
#endif
#endif /* INC_BOARD_H_ */






