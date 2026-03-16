#ifndef INC_CLOSELOOP_H_
#define INC_CLOSELOOP_H_
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <math.h>
#include "main.h"
#include "stm32h7xx_hal.h"
#include "dac81416.h"
#include "Protocol.h"
#include "board.h"
#include "dac_spi_comm.h"
#include "usbd_cdc.h"
#include "usbd_cdc_if.h"
#include "usb_device.h"
#include "stm32h7xx_hal_gpio.h"
typedef struct cfgk
{
	 uint8_t channels[8];
	   float rate[4]; /*For Soft supports*/
	uint16_t aim[4];  /*For soft supports*/
	uint16_t tolerence[4]; /*For soft supports*/
	 uint8_t chCount;
	 uint8_t linkChCount;
	 uint8_t linkCh[8];
	   float hardRate; /*For hard supports*/
	uint16_t hardAim;  /*For hard supports*/
	uint16_t hardTolu; /*For hard supports*/
}chGrpInfo;

typedef struct flags
{
	uint8_t initFlag;
	uint8_t finalFlag;
	uint8_t fineTuning1;
	uint8_t fineTuning2;
	uint8_t hardTuning;
	uint8_t mainWhileTrue;
	uint8_t acc;
	uint8_t acheiveHard;
	uint8_t acheiveSoft;
	uint8_t hardExcluded;
}flag;

typedef struct grpPart
{
	  float aimuData;
	  float toluData;
	uint8_t index;
	uint8_t noOfGroups;
	uint8_t offset;
	uint8_t limitForSoft;
	uint8_t limitForHard;
	uint8_t hsStrIdx;
	uint8_t hsEndIdx;
}grpPart; /*Partitions section*/

typedef struct counters
{
	uint8_t hardCounter;
	uint8_t goalToAcheive;
	uint8_t finalCheckEverything;
	uint8_t totalSoftCount;
	uint8_t ssChannelNums[22];
	uint8_t totSsChIdx;
	uint8_t channelHardIgnore[3];
	uint8_t channelSoftIgnore[22];
}counter;
/*-------Switch Macros --------*/
#define INIT_FINAL 			1
#define FINE_ONE			2
#define FINE_TWO			3
#define HARD_TUNE			4
/*-----------------------------*/

/*--------Other Macros --------*/
#define INIT_PRESS_IDX		0
#define FINAL_PRESS_IDX		1
#define FINE_ONE_IDX		2
#define FINE_TWO_IDX		3
#define START_OF_IDX		8
/*-----------------------------*/

/*-----------------------------*/
#define HS_1				0
#define HS_2				1
#define HS_3				2
/*----------------------------*/

/*-----------------------------*/
extern HS_SSConfig lc[25];
extern uint8_t tempHostCommand[];
/*----------------------------*/
void   groupPartition (uint8_t *buff);
void   closeLoopAlgorithm (void);
short  calculateDacCode(double setLoad);
double calculateDacToNewton(double codeValue);
float gramsToNewton(uint16_t value);
double goalValue90(double setLoad);
void dataReceivingProcess(void);
void DacClShutDown(void);

#endif /* INC_CLOSELOOP_H_ */
