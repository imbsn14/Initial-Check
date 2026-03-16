/*
 * DAQ_Selftest.h
 *
 *  Created on: Jul 4, 2024
 *      Author: gunas
 */

#ifndef INC_DAQ_SELFTEST_H_
#define INC_DAQ_SELFTEST_H_

#include "stm32h7xx_hal.h"

//function prototypes
int selftest_dac_adc();
int differential_path();
int selftest_rs485();
int selftestPost(uint8_t* ack);

#endif /* INC_DAQ_SELFTEST_H_ */
