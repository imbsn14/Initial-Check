#include "daq_host_comm.h"

uint8_t clFlag = 0;
void Parse_Command(uint8_t Host_Command)
{
	uint32_t i=0;
	uint8_t ack[50]={0};
	//Debuf Info
#ifdef DEBUG_INFO
//	HAL_UART_Transmit(&huart1,"Host Command Received",21,1000);
#endif
	switch(Host_Command)
	{
	case MAIN_SCREEN_START:
	{
		uint8_t status;
		uint8_t str[5]={0};
		memcpy(str, &tempHostCommand[6],2);
		str[2] = '\0';
		status = atoi(str);
		if(status == 1)
		{
			mainScreenFlag = 1;
		}
		else
		{
			app_exit = 1;
			mainScreenFlag = 0;
		}

#ifdef HS
		CDC_Transmit_HS(MAIN_SCREEN_START_PACK,6);
#else
		CDC_Transmit_FS(MAIN_SCREEN_START_PACK,6);
		//USBD_LL_FlushEP(&hUsbDeviceFS,CDC_OUT_EP);  //clear receive buffer
		//USBD_LL_FlushEP(&hUsbDeviceFS,CDC_IN_EP);   //clear transmit buffer
#endif
		//HAL_UART_Transmit(&huart5,(uint8_t *)SET_MAIN_SCREEN_START_PACK,sizeof(SET_MAIN_SCREEN_START_PACK),1000);
		break;
	}
	/*2. Actual Close Loop*/
	case SET_CLOSEDLOOP:
	{
		clFlag = 1;
		closeLoopAlgorithm();
		break;
	}
	case GET_CARD_STATUS:
	{
		uint8_t pack[13]={GET_CARD_STATUS_PACK};
		pack[6] = post_result[0];
		pack[7] = post_result[1];
		pack[8] = post_result[2];
		memcpy(&pack[9],&board_id,4);
#ifdef HS
		CDC_Transmit_HS(pack,strlen(pack));
#else
		CDC_Transmit_FS(pack,strlen(pack));
#endif
		break;
	}
	case SET_HS_CFG:
	{
		uint32_t index = 6;//uint8_t
		cardNum = 1;
		for(int i=0;i<3;i++)
		{
			uint8_t temp[3];
			memcpy(temp,&tempHostCommand[index],2);
			temp[2]= '\0';
			index+=2;
			hs[i] = atoi((char *)temp);
		}
		for(int i=0;i<3;i++)
		{
			lc[hs[i] - 1].isHS = TRUE; //TRUE
		}
		uint8_t pck[50]={0};
		memcpy(pck,(uint8_t *)SET_HS_CFG_PACK,6);
		memcpy(&pck[6],&tempHostCommand[6],6);
		HAL_UART_Transmit(&huart5,(uint8_t *)SET_HS_CFG_PACK,16,1000);
#ifdef HS
		CDC_Transmit_HS(pck,12);

#else
		CDC_Transmit_FS(pck,12);
#endif
		break;
	}

	case SET_SS_CFG:
	{
		//get no.of lc from host and decide the nums.
		uint32_t ind = 6;
		uint8_t nlcs = 0;
		memcpy(&nlcs,&tempHostCommand[6],1);
		nloadcells = nlcs;

		uint8_t tpck[100]={0};
		memcpy(tpck,SET_SS_CFG_PACK,6);

		for(i=0;i<nloadcells;i++)
		{
			ss[i] = tempHostCommand[i + 7];
			tpck[i+6] = tempHostCommand[i + 7];   //send back channels selected with acknowledgement
		}

#ifdef HS
		CDC_Transmit_HS(tpck,6 + nloadcells);

#else
		CDC_Transmit_FS(tpck,6 + nloadcells);
#endif
		break;
	}
	case SET_INP_MODE:
	{
		uint8_t mode;
		mode = tempHostCommand[6];
		if(mode == 1)
		{
			select_lc_input = LOADCELL;
		}
		else if(mode == 2)
		{
			select_lc_input = LOADCELL_INDICATOR;
		}
#ifdef HS
		CDC_Transmit_HS((uint8_t *)SET_INP_MODE_PACK,strlen(SET_INP_MODE_PACK));

#else
		memset(app_rx_buffer, 0, 512);
		CDC_Transmit_FS((uint8_t *)SET_INP_MODE_PACK,strlen(SET_INP_MODE_PACK));
#endif
		break;
	}
	case GET_HS_READING:
	{
		uint8_t sendHsRead[12] = {0};//send cmd data

		memcpy(sendHsRead,GET_HS_READINGS_PACK,6);
		for(i=0;i<3;i++)
		{
			/*Bug Fixed here*/
			memcpy(&sendHsRead[(i*2)+6], &lc[hs[i]-1].readLoadValue, 2);

		}

#ifdef HS
		CDC_Transmit_HS(sendHsRead,12);

#else
		memset(app_rx_buffer, 0, 512);
		CDC_Transmit_FS(sendHsRead,12);
#endif
		break;
	}
	/*7. Get Load cell reading */
	case GET_LC:
	{
		uint8_t sendLcData[100];
		uint8_t index = 6;
		memcpy(sendLcData, GET_LC_PACK,6);
		int dataLen = 0;
		if(cardNum == 1)         /* if Hard Support presence/card1*/
		{
			memcpy(&sendLcData[6],&lc[0].readLoadValue,2); index += 2;  /*Hard support 1*/
			memcpy(&sendLcData[8],&lc[1].readLoadValue,2); index += 2;  /*Hard support 2*/
			memcpy(&sendLcData[10],&lc[2].readLoadValue,2);index += 2;  /*Hard support 3*/

			for(int i = 0; i < nloadcells ; i++)
			{
				memcpy(&sendLcData[(i*2)+12],&lc[ss[i] - 1].readLoadValue,2);
				index += 2;
			}
			for(int i = 0; i < nloadcells ; i++)
			{
				memcpy(&sendLcData[(i*2) + 12 + (nloadcells*2)],&lc[ss[i] - 1].readPsValue,2);
				index  += 2;
			}
			sendLcData[index++] = phaseStatusId;
			sendLcData[index] = phaseGroup;
			dataLen = 6 + 6 + 1 + 1 + (nloadcells* 4);
		}
		else  /*Without Hard support/card2*/
		{
			for(int i = 0; i < nloadcells ; i++)
			{
				memcpy(&sendLcData[(i*2)+6],&lc[ss[i] - 1].readLoadValue,2);
			}
			for(int i = 0; i < nloadcells ; i++)
			{
				memcpy(&sendLcData[(i*2) + 6 + (nloadcells*2)],&lc[ss[i] - 1].readPsValue,2);
			}
			dataLen = 6 + (nloadcells* 4);
		}
#ifdef HS
		CDC_Transmit_HS(sendLcData,dataLen);
#else
		memset(app_rx_buffer, 0, 512);
		CDC_Transmit_FS(sendLcData,dataLen);
#endif
		break;
	}

	case RESET_DAC:
	{
		reset_dac = 1;
		if(clFlag)
		{
//			memset(flags,0,sizeof(flags));
			hardTuningFlag = 0;
			DacClShutDown();
			clFlag = 0;
		}
		else
		{

			DAC_shutdown();
		}
#ifdef HS
		CDC_Transmit_HS(RESET_DAC_PACK,6);
#else
		memset(app_rx_buffer, 0, 512);
		CDC_Transmit_FS(RESET_DAC_PACK,6 );
#endif
		break;

	}
	case SET_LOAD:
	{
		uint16_t dacCode = 0;
		uint8_t num;
		uint8_t chNum = 0;

		memcpy(&num,&tempHostCommand[6],1);

		for(int i = 0; i < num; i++)
		{
			memcpy(&chNum,&tempHostCommand[ (i*3) + 7],1);     //get channel
			memcpy(&dacCode,&tempHostCommand[ (i*3) + 7 + 1],2);   //that channel's dac code to set
			lc[chNum - 1].setLoadValue = dacCode;    //that channel's dac code to set is stored in datastructure for reference
			start_dac_conversion(chNum,dacCode);  //driving dac for that channel with dac code
			HAL_Delay(1);
		}
#ifdef HS
		CDC_Transmit_HS(SET_LOAD_PACK,6);
#else
		memset(app_rx_buffer, 0, 512);
		CDC_Transmit_FS(SET_LOAD_PACK,6);
#endif
		break;
	}
/*10. Common Set Button Only for  */
	case COMMON_SET:
	{
		uint8_t count = tempHostCommand[8]; // Doubt in this code.
		parseAndSetDac(tempHostCommand, count);
#ifdef HS
		CDC_Transmit_HS(COMMON_SET_PACK,6);
#else
		memset(app_rx_buffer, 0, 512);
		CDC_Transmit_FS(COMMON_SET_PACK,6);
#endif
		break;
	}
/*11. Open Loop + Start*/
	case OPEN_LOOP:
	{
		uint8_t count = tempHostCommand[6];
		parseAndSetDac(tempHostCommand, count);
#ifdef HS
		CDC_Transmit_HS(OPEN_LOOP_PACK,6);
#else
		memset(app_rx_buffer, 0, 512);
		CDC_Transmit_FS(OPEN_LOOP_PACK,6);
#endif
		break;
	}
/*12. CL Group Partition */
	case CLOSE_LOOP:
	{
//		CDC_Transmit_FS((uint8_t *)"545514", 6);
		groupPartition(tempHostCommand);
		gpFlag = 0;
#ifdef HS
		CDC_Transmit_HS((uint8_t *)"545514",6);
#else
		memset(app_rx_buffer, 0, 512);
		CDC_Transmit_FS((uint8_t *)"545514",6);
#endif
		break;
	}
/*13. Phase Exit Button*/
	case PHASE_EXIT:
	{
		flags.mainWhileTrue = 0;
		flags.fineTuning1 = 0;
		flags.fineTuning2 = 0;
		flags.hardTuning = 0;
		flags.initFlag = 0;
		flags.finalFlag = 0;
		hardTuningFlag = 0;
#ifdef HS
		CDC_Transmit_HS((uint8_t *)"545515",6);
#else
		CDC_Transmit_FS((uint8_t *)"545515",6);
#endif
		break;
	}
	case HARD_EXCLUDED:
	{
		flags.hardExcluded = 1;
#ifdef HS
		CDC_Transmit_HS((uint8_t *)"545517",6);
#else
		CDC_Transmit_FS((uint8_t *)"545517",6);
#endif
		break;
	}

	default:
	{
#ifdef HS
		CDC_Transmit_HS(NACK,6);

#else
		CDC_Transmit_FS(NACK,6);
#endif

		break;
	}
  }
}
extern uint32_t toggle;
void ledToggling()
{
	//HAL_GPIO_WritePin(GPIOI,GPIO_PIN_5,GPIO_PIN_RESET);
	if(toggle)
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_RESET); //RELAY led off
		toggle = 0;
	}
	else
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_SET); //RELAY led off
		toggle = 1;
	}
	//HAL_Delay(delay);
}

void parseAndSetDac(uint8_t *cmdBuffer, uint8_t count)
{
	uint8_t chNum;
	uint16_t dacCode;
	for(int i=0; i<count; i++)
	{
		memcpy(&chNum,&tempHostCommand[(i*3)+9],1);
		memcpy(&dacCode,&tempHostCommand[(i*3)+10],2);
		if(lc[chNum-1].setLoadValue != dacCode)
		{
			lc[chNum-1].setLoadValue = dacCode;
			start_dac_conversion(chNum, dacCode);
		}
	}
}

