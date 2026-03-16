/*
 * daq_host_comm.h
 */
#ifndef INC_DAQ_HOST_COMM_H_
#define INC_DAQ_HOST_COMM_H_

/*Includes*/
#include <main.h>
#include <closeLoop.h>
#include "Protocol.h"
#include "usbd_cdc_if.h"
#include "usbd_cdc.h"
#include "Loadcells.h"
#include "dac_spi_comm.h"
#include "pressuresensor.h"

#define HS 1
/*Extern Variables*/
extern USBD_HandleTypeDef hUsbDeviceHS;
extern USBD_HandleTypeDef hUsbDeviceFS;
//extern uint8_t UserRxBufferFS[];
extern uint8_t UserRxBufferHS[];
extern uint8_t reset_dac;
extern uint8_t emptyPacket[];  // Empty packet (1-byte)
extern uint8_t hs[];
extern uint8_t ss[];
extern uint8_t post_result[];
extern uint32_t mainScreenFlag;
extern UART_HandleTypeDef huart5;
extern uint8_t nloadcells;
extern int board_id;
extern uint8_t select_lc_input;
extern uint8_t cardNum;
extern uint8_t app_exit;
extern flag flags;
extern uint8_t app_rx_buffer[];
extern uint8_t gpFlag;
extern volatile uint8_t hardTuningFlag;
extern volatile uint8_t phaseStatusId;
extern volatile uint8_t phaseGroup;
#endif /* INC_DAQ_HOST_COMM_H_ */
