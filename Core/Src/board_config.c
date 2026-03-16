            #include "board.h"
#include "dac81416.h"

// Load Cells related

DAQ_portpin_t LC_PGA1_gain_pp[5] = {
		{GPIOF, GPIO_PIN_1},
		{GPIOF, GPIO_PIN_2},
		{GPIOI, GPIO_PIN_12},
		{GPIOI, GPIO_PIN_13},
		{GPIOI, GPIO_PIN_14}
};

DAQ_portpin_t LC_PGA1_error = {GPIOF, GPIO_PIN_3};

ushort LC_PGA1_gain_values[MAX_CHANNELS] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x010, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16
};

DAQ_portpin_t LC_PGA2_gain_pp[2] = {
		{GPIOA, GPIO_PIN_1},
		{GPIOA, GPIO_PIN_2}
};

ushort LC_PGA2_gain_values[MAX_CHANNELS] = {0x17, 0x18, 0x19, 0x20, 0x21, 0x22, 0x23, 0x24,0x25 //only two pins
};

DAQ_portpin_t LC_Mux[4] = {
		{GPIOG, GPIO_PIN_4},
		{GPIOG, GPIO_PIN_5},
		{GPIOG, GPIO_PIN_6},
		{GPIOG, GPIO_PIN_7}
};

DAQ_portpin_t LC_Mux_Enable = {GPIOG, GPIO_PIN_3};
DAQ_portpin_t LC_error_flag = {GPIOF, GPIO_PIN_3};
ulong LC_values[MAX_CHANNELS];                          //change it to a structure

// Pressure sensor related
unsigned long PS_values[MAX_CHANNELS];

DAQ_portpin_t PS_Mux[4] = {
		{GPIOH, GPIO_PIN_15},
		{GPIOI, GPIO_PIN_0},
		{GPIOI, GPIO_PIN_1},
		{GPIOI, GPIO_PIN_2}
};

DAQ_portpin_t PS_Mux_Enable = {GPIOH, GPIO_PIN_14};

uint8_t PS_PGA_gain_values[MAX_CHANNELS] = {
		0x01, 0x02, 0x03, 0x01, 0x02, 0x03,
		0x01, 0x02, 0x03, 0x01, 0x02, 0x03
};

//DAC related
ushort DAC_values[MAX_CHANNELS];
uint16_t dac81416_spi_cfg_value ;
//DAQ_portpin_t DAC_SPI_NSS ={GPIOE,GPIO_PIN_5};

//selftest related

#define SELFTEST_DAC_CHNUM 13
ushort selftest_dac_value = 5;

DAQ_portpin_t SP4T_en = {GPIOH, GPIO_PIN_6};
DAQ_portpin_t SP4T_A0 = {GPIOH, GPIO_PIN_7};
DAQ_portpin_t SP4T_A1 = {GPIOH, GPIO_PIN_8};

DAQ_portpin_t VI_en = {GPIOJ, GPIO_PIN_12};
DAQ_portpin_t VI_error = {GPIOD, GPIO_PIN_7};

#define SELFTEST_ADC_CHANNEL1 14
#define SELFTEST_ADC_CHANNEL2 15

ulong selftest_ch1_expected_value = 5;
ulong selftest_ch2_expected_value = 5;

DAQ_portpin_t DPDT_Enable = {GPIOJ, GPIO_PIN_15};
DAQ_portpin_t DPDT_Out_D = {GPIOG, GPIO_PIN_9};

/*-------------------------------------------------------------------------------------------------------------- */
/* Selftest Post Related */
/* 1. LED */
DAQ_portpin_t LED_Selftest_SPDT = {GPIOI,GPIO_PIN_5};
DAQ_portpin_t LED_ONOFF_CTRL   = {GPIOI,GPIO_PIN_6};
/* 2. RELAY */
DAQ_portpin_t Relay_Selftest_SPDT = {GPIOE,GPIO_PIN_0};
DAQ_portpin_t Relay_ONOFF_CTRL = {GPIOB,GPIO_PIN_9};
/* 3. SWITCH */
DAQ_portpin_t Switch_control_SPDT = {GPIOK,GPIO_PIN_5};
DAQ_portpin_t Switch_Status_MCU = {GPIOK, GPIO_PIN_4};
/*-------------------------------------------------------------------------------------------------------------- */


