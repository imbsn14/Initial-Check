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
#include "usb_device.h"
#include "stm32h7xx_hal_gpio.h"

extern volatile uint32_t hostDataAvailable;
extern USBD_HandleTypeDef hUsbDeviceHS;
extern USBD_HandleTypeDef hUsbDeviceFS;
extern uint8_t UserRxBufferFS[];
extern uint8_t UserRxBufferHS[];
extern uint32_t receivedDataLenHs;
extern uint32_t receivedDataLenFs;
extern uint8_t UartInterruptFlag;

#define INITIALACC_456	1
#define FINALACC_456	2
#define INITIALACC_789	3
#define FINALACC_789	4
#define FINETUNING_ONE	5
#define FINETUNING_TWO	6
#define GOTOHARD		7

#define INITIALCHECK1	10 /*Changed from 0.1 to 0.3*/
#define INITIALCHECK2	0.5
#define FINETUNPRESS	0.152
#define INITIALPRESSURE 0.8 /*Changed from 0.152 to 0.052*/
#define INITIALPRESSURE2 4
#define FINETUN456		 1.5
#define FINETUN789		0.8

//short calculateDacCode(double setLoad)  //N->Daccode
//{
//	short dacCode = 43.0428 * (setLoad + 30.234);
////    short dacCode = ((setLoad + 30.24116)*65536)/(10*152.25776)  ;  //converting weight into DAC code
//	return dacCode;
//}
//
//double calculateDacToNewton(double codeValue) /*Convert Dac -> Newton*/
//{
//	double retval = (codeValue / 43.0428) - 30.234;
//	return retval;
//}
//
//double gramsToNewton(uint16_t value) {
//	double finalVal = (value / 1000) * 9.81;
//	return finalVal;
//
//}
//double goalValue90(double setLoad) {
//	double goal90 = (90 / 100) * setLoad;
//	return goal90;
//}
//void dataReceivingProcess()
//{
//	int counter = 0;
//	while (counter < 10 )
//	{
//		HAL_Delay(1000);
//		uint32_t startTick = HAL_GetTick();
//		middleProcess();
//		uint32_t endTick = HAL_GetTick();
//		uint32_t elapsedTime = endTick - startTick;
//		counter++;
//	}
//}

void glowingLed() {
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_RESET); //RELAY led on
	HAL_Delay(2000);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_SET); //RELAY led on
	HAL_Delay(2000);
}
//void closeLoop()
//{
//	float initialPressure = 0.8, initialPressure2 = 3, fineTun456 = 1.5, fineTun789 = 0.7;
//	int start, end, i, goalToAcheive = 3, acceleration = INITIALACC_456;
//	uint16_t initialCheck = 1000, finalCheck456 = 4477, finalCheck789 = 1691 /*1691*/; /* finalCheck2_456 = 5316, finalCheck2_789=2295 */
//	int finalCheckEverything;
//	int countForSoft = 6, countForHard = 3;
//	int channelIgnore456[3] = { 1, 1, 1 };
//	int channelIgnore789[3] = { true, true, true };
//	int channelIgnoreSoft[6] = { true, true, true, true, true, true };
//	int channelIgnoreHard[3] = { true, true, true };
//	short data;
//	short dynamicData = 30;
//	int acheivedSoft = 0,acheivedHard = 0;
//	bool mainTrue = true, initialAcc456 = true, finalAcc456 = false, fineTuning_1 = false, fineTuning_2 = false;
//	bool initialAcc789 = true, finalAcc789 = false, hardTuning = false; /* finalAcc2_456 = false, finalAcc2_789 = false */
//	lc[3].multiFactor = lc[4].multiFactor = lc[5].multiFactor = initialPressure;
//	lc[6].multiFactor = lc[7].multiFactor = lc[8].multiFactor = initialPressure2;
//	while (mainTrue)
//	{
//		switch (acceleration)
//		{
//		/*1. Initial Acceleration for 456 */
//		case INITIALACC_456:
//		{
//			/*Checking For Loop*/
//			while (initialAcc456)
//			{
//				start = 3, end = 6;
//				for (i = start; i < end; i++)
//				{
//					volatile short tempData = read_daqRs485(i+1);
//					lc[i].readLoadValue = tempData;
//					/*Compare with tempData and Goal value*/
//					if (channelIgnore456[i - 3] && (lc[i].readLoadValue >= initialCheck))
//					{
//						channelIgnore456[i-3] = 0;
//						lc[i].multiFactor -= initialPressure;
//						goalToAcheive--;
//					}
//					if (channelIgnore456[i - 3])
//					{
//						data = calculateDacCode(lc[i].multiFactor);-
//						lc[i].multiFactor += initialPressure;
//						start_dac_conversion(i + 1, data);
//					}1
//					if (!goalToAcheive)
//					{
//						goalToAcheive = 3;
//						acceleration = FINALACC_456;
//						channelIgnore456[0] = channelIgnore456[1] = channelIgnore456[2] = 1;
//						initialAcc456 = false;
////						mainTrue = false;
//						finalAcc456 = true;
//						break; /*Break the for Loop and go to next state*/
//					}
//					HAL_GPIO_WritePin(GPIOI, GPIO_PIN_6, GPIO_PIN_SET); //lED oFF
//					HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_RESET); //RELAY led on
//				}/*For Loop ends here*/
//
//				dataReceivingProcess();
//				/*Middle Process and Led Toggling*/
//
//			}/*While Loop for Initial Acc ends here*/
//
//			break;
//
//		}/*Case Initial456 Ending*/
//		/*2. Final Acceleration for 456*/
//		case FINALACC_456:
//		{
//			while(finalAcc456)
//			{
//				start = 3, end = 6;
//				float newData = 4; /*Changing from 2.745 to 0.152 to 0.5 to 2*/
//				for(i=start;i<end;i++)
//				{
//					volatile short tempData = read_daqRs485(i+1);
//					lc[i].readLoadValue = tempData;
//					if((channelIgnore456[i-3]) && ((lc[i].readLoadValue) >=  finalCheck456))
//					{
//						channelIgnore456[i-3] = 0;
//						goalToAcheive--;
//					}
//					if(channelIgnore456[i-3])
//					{
//						data = calculateDacCode(newData + lc[i].multiFactor);
//						lc[i].multiFactor += newData;
//						start_dac_conversion(i+1, data);
//					}
//					if(!goalToAcheive)
//					{
//						goalToAcheive = 3;
//						acceleration = INITIALACC_789;
//						channelIgnore456[0] = channelIgnore456[1] = channelIgnore456[2] = 1;
//						finalAcc456 = false;
////						mainTrue = false;
//						initialAcc789 = true;
//						break; /*Breaking from this State*/
//					}
//					HAL_GPIO_WritePin(GPIOI,GPIO_PIN_6,GPIO_PIN_RESET); 	//led on
//					HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_RESET); //RELAY led on
//
//				}/*For Loop Ends Here*/
//				dataReceivingProcess();
//			}
//			break;/*While loop for Final456 ends here.*/
//		}/*Case Final456 Ending*/
////		/*3. Initial Acceleration for 789*/
//		case INITIALACC_789:
//		{
//			while(initialAcc789)
//			{
//				start= 6, end = 9;
//				for(i=start;i<end;i++)
//				{
//					volatile short tempData = read_daqRs485(i+1);
//					lc[i].readLoadValue = tempData;
//					if((channelIgnore789[i-6]) && ((lc[i].readLoadValue)> initialCheck))
//					{
//						channelIgnore789[i-6] = 0;
//						lc[i].multiFactor -= initialPressure2;
//						goalToAcheive--;
//					}
//					if(channelIgnore789[i-6])
//					{
//						data = calculateDacCode(lc[i].multiFactor);
//						lc[i].multiFactor += initialPressure2;
//						start_dac_conversion(i+1, data);
//					}
//					if(!goalToAcheive)
//					{
//						goalToAcheive = 3;
//						channelIgnore789[0] = channelIgnore789[1] = channelIgnore789[2] = 1;
//						acceleration = FINALACC_789;
//						initialAcc789 = false;
//						finalAcc789   = true;
////						mainTrue = false;
//						break;
//					}
//					HAL_GPIO_WritePin(GPIOI,GPIO_PIN_6,GPIO_PIN_RESET); 	//led on
//					HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_SET); //RELAY led off
//				}/*For Loop Ends Here*/
//				dataReceivingProcess();
//			}
//			break;
//
//		}/*Case Initial789 Ends Here*/
//		/*4. Final Acceleration for 789*/
//		case FINALACC_789:
//		{
//
//			while(finalAcc789)
//			{
//				start = 6, end = 9;
//				float newData = 1 ; /*Changing from 1.185 to 0.152 to 0.5*/
//				for(i=start;i<end;i++)
//				{
//					volatile short tempData = read_daqRs485(i+1);
//					lc[i].readLoadValue = tempData;
//					if((channelIgnore789[i-6]) && ((lc[i].readLoadValue) >= finalCheck789))
//					{
//						channelIgnore789[i-6] = 0;
//						goalToAcheive--;
//					}
//					if(channelIgnore789[i-6])
//					{
//						data = calculateDacCode(newData + lc[i].multiFactor);
//						lc[i].multiFactor += newData;
//						start_dac_conversion(i+1, data);
//					}
//					if(!goalToAcheive)
//					{
//						goalToAcheive = 6;
//						acceleration = FINETUNING_ONE;
//						channelIgnore789[0] = channelIgnore789[1] = channelIgnore789[2] = 1;
//						finalAcc789 = false;
//						fineTuning_1 = true;
//						break;
//					}
//					HAL_GPIO_WritePin(GPIOI,GPIO_PIN_6,GPIO_PIN_RESET); 	//led off
//					HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_RESET); //RELAY led off
//				}/*For Loop Ends Here*/
//				dataReceivingProcess();
//			} /*While Loop Ends Here*/
//			break;
//		}/*Case for Final Acceleration for 789 achieves*/
//
//		/*5. Finetuning 1 Starts here*/
//		case FINETUNING_ONE: /* FINALACC2_456 */
//		{
//			while(fineTuning_1) /* finalAcc2_456 */
//			{
//				start = 3, end = 9;
//				short dataArray[6]= {5596,5596,5596,2416,2416,2416};
//				for(i=start;i<end;i++)
//				{
//					volatile short tempData = read_daqRs485(i+1);
//					lc[i].readLoadValue = tempData;
//					if((channelIgnoreSoft[i-3]) && ((lc[i].readLoadValue) >=  (0.95*dataArray[i-3]))) /* finalCheck2_456 = 5316 */
//					{
//						channelIgnoreSoft[i-3] = 0;
//						countForSoft--;
//					}
//					if(channelIgnoreSoft[i-3])
//					{
//						if(i >= 3 && i < 6)
//						{
//							data = calculateDacCode(lc[i].multiFactor + fineTun456);
//							lc[i].multiFactor += fineTun456;
//						}
//						else
//						{
//							data = calculateDacCode(lc[i].multiFactor + fineTun789);
//							lc[i].multiFactor += fineTun789;
//						}
//						start_dac_conversion(i+1, data);
//					}
//					if(!countForSoft)
//					{
//						countForSoft = 6;
//						acceleration = FINETUNING_TWO;
//						channelIgnoreSoft[0] = channelIgnoreSoft[1] = channelIgnoreSoft[2] = 1;
//						channelIgnoreSoft[3] = channelIgnoreSoft[4] = channelIgnoreSoft[5] = 1;
//						fineTuning_1 = false;
//						fineTuning_2 = true;
//						break; /*Breaking from this State*/
//					}
//					HAL_GPIO_WritePin(GPIOI,GPIO_PIN_6,GPIO_PIN_SET); 	//led off
//					HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_RESET); //RELAY led on
//				}/*For Loop Ends Here*/
//				dataReceivingProcess();
//			}
//			break;/*While loop for Finetuning_1 ends here.*/
//		}/*Case FineTuning_1 Ending*/
//
//		/*5. FineTuning_2 Starts Here */
//		case FINETUNING_TWO:
//		{
//label1:
//			int acheivedSoft = 0;
//			while(fineTuning_2)
//			{
//				start = 3, end = 9;
//				short dataArray[6]= {5596,5596,5596,2416,2416,2416};
//				for (i=start; i<end; i++)
//				{
//					volatile short tempData = read_daqRs485(i+1);
//					lc[i].readLoadValue = tempData;
//					if (channelIgnoreSoft[i-3] &&
//					   ((lc[i].readLoadValue) >= dataArray[i-3] -dynamicData) && ((lc[i].readLoadValue) <= dataArray[i-3] + dynamicData ))
//					{
//						channelIgnoreSoft[i - 3] = false;
//					}
//
//					if(((lc[i].readLoadValue) <= dataArray[i-3] - dynamicData) && channelIgnoreSoft[i-3])
//					{
//						data = calculateDacCode(lc[i].multiFactor + FINETUNPRESS);
//						lc[i].multiFactor += FINETUNPRESS;
//						start_dac_conversion(i+1, data);
//					}
//					if(((lc[i].readLoadValue) >= dataArray[i-3] + dynamicData) && channelIgnoreSoft[i-3])
//					{
//						data = calculateDacCode(lc[i].multiFactor - FINETUNPRESS);
//						lc[i].multiFactor -= FINETUNPRESS;
//						start_dac_conversion(i+1, data);
//					}
//					if(!countForSoft)
//					{
//						countForSoft = 6;
//						acceleration = GOTOHARD;
//						acheivedSoft = 1;
//						channelIgnoreSoft[0] = channelIgnoreSoft[1] = channelIgnoreSoft[2] = 1;
//						channelIgnoreSoft[3] = channelIgnoreSoft[4] = channelIgnoreSoft[5] = 1;
////						goto label1;
//						fineTuning_2 = false;
////						mainTrue = false;
//						hardTuning = true;
//						break;
//					}
//					HAL_GPIO_WritePin(GPIOI,GPIO_PIN_6,GPIO_PIN_RESET); //led On
//					HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_SET); //RELAY led off
//				}/*For Loop Ends Here*/
//				dataReceivingProcess();
//				if(!acheivedSoft)
//				{
//					int j = 3;
//					while(j<9)
//					{
//						volatile short tempData = read_daqRs485(j+1);
//						lc[j].readLoadValue = tempData;
//
//						if(((lc[j].readLoadValue) >= dataArray[j-3] - dynamicData) &&
//						   ((lc[j].readLoadValue) <= dataArray[j-3] + dynamicData))
//						{
//							channelIgnoreSoft[j-3] = false;
//							countForSoft--;
//						}
//						else
//						{
//							channelIgnoreSoft[j-3] = true;
//						}
//						j++;
//					}/*Nested WHile Loop ends*/
//					if(countForSoft != 0)
//					{
//						countForSoft = 6;
//					}
//				} /*Achieved Soft Ends here*/
//
//			}/*While Loop Ends Here*/
//			break;
//		}/*Case Finetuning Ends Here*/
//		/*6. Hardsupports tuning starts here*/
//		case GOTOHARD:
//		{
//			int counter = 3;
//			dynamicData = 61;
//			finalCheckEverything = 6;
//			short softDataArray[6] = {5596,5596,5596,2415,2415,2415};
//			short hardArray[3] = {2416,2416,2416};
//			while(hardTuning)
//			{
//				start = 0, end = 3;
//				for(i=start;i<end;i++)
//				{
//					volatile short tempData = read_daqRs485(i+1);
//					lc[i].readLoadValue = tempData;
//					if(channelIgnoreHard[i] &&
//					  ((lc[i].readLoadValue >= hardArray[i]- dynamicData) &&
//					  (lc[i].readLoadValue <= hardArray[i]+ dynamicData)))
//					{
//						channelIgnoreHard[i] = false;
//					}
//					if(channelIgnoreHard[i])
//					{
//						switch(i)
//						{
//						case 0: /*1st Hard Support*/
//						{
//							/*Lesser than Goal Value*/
//							if((lc[i].readLoadValue < hardArray[0]))
//							{
//								short data1 = calculateDacCode(lc[3].multiFactor - 0.152);
//								short data2 = calculateDacCode(lc[6].multiFactor - 0.152);
//								lc[3].multiFactor -= 0.152 ;
//								lc[6].multiFactor -= 0.152;
//								start_dac_conversion(4, data1);
//								start_dac_conversion(7, data2);
//
//							}
//							/*Greater than Goal Value*/
//							else
//							{
//								short data1 = calculateDacCode(lc[3].multiFactor + 0.152);
//								short data2 = calculateDacCode(lc[6].multiFactor + 0.152);
//								lc[3].multiFactor += 0.152 ;
//								lc[6].multiFactor += 0.152;
//								start_dac_conversion(4, data1);
//								start_dac_conversion(7, data2);
//							}
//							break;
//						}
//						case 1:
//						{
//							if(lc[i].readLoadValue < hardArray[1])
//							{
//								short data1 = calculateDacCode(lc[4].multiFactor - 0.152);
//								short data2 = calculateDacCode(lc[7].multiFactor - 0.152);
//								lc[4].multiFactor -= 0.152 ;
//								lc[7].multiFactor -= 0.152;
//								start_dac_conversion(5, data1);
//								start_dac_conversion(8, data2);
//							}
//							else
//							{
//								short data1 = calculateDacCode(lc[4].multiFactor + 0.152);
//								short data2 = calculateDacCode(lc[7].multiFactor + 0.152);
//								lc[4].multiFactor += 0.152 ;
//								lc[7].multiFactor += 0.152;
//								start_dac_conversion(5, data1);
//								start_dac_conversion(8, data2);
//							}
//							break;
//						}
//						case 2:
//						{
//							if(lc[i].readLoadValue < hardArray[2])
//							{
//								short data1 = calculateDacCode(lc[5].multiFactor - 0.152);
//								short data2 = calculateDacCode(lc[8].multiFactor - 0.152);
//								lc[5].multiFactor -= 0.152;
//								lc[8].multiFactor -= 0.152;
//								start_dac_conversion(6, data1);
//								start_dac_conversion(9, data2);
//							}
//							else
//							{
//								short data1 = calculateDacCode(lc[5].multiFactor + 0.152);
//								short data2 = calculateDacCode(lc[8].multiFactor + 0.152);
//								lc[5].multiFactor += 0.152;
//								lc[8].multiFactor += 0.152;
//								start_dac_conversion(6, data1);
//								start_dac_conversion(9, data2);
//							}
//							break;
//						}
//
//						}/*Nested Switch case Ends here*/
//					}/*2nd if Condition Ends Here*/ /*if (channelIgnoreHard[i])*/
//					if(!counter)
//					{
//						counter = 3;
//						acheivedHard = 1;
//						int j = 3;
//						while(j<9)
//						{
//							lc[j].readLoadValue = read_daqRs485(j+1);
//							if((lc[j].readLoadValue >= softDataArray[j-3] - dynamicData) && (lc[j].readLoadValue <= softDataArray[j-3] + dynamicData))
//							{
//								finalCheckEverything--;
//							}
//							j++;
//						}
//						if(finalCheckEverything == 0)
//						{
////							mainTrue = false;    //3 lines changed by Akshay
////							hardTuning = false;
////							break;
//
//							// Edited by Akshay
//							fineTuning_2 = true;
//							finalCheckEverything  = 6;
//							acheivedSoft = 0;
//							acheivedHard = 0;
//							channelIgnoreHard[0] = channelIgnoreHard[1] = channelIgnoreHard[2] = 1;
//							goto label1;
//							// Edited by Akshay
//
//						}
//						else if(finalCheckEverything!= 0)
//						{
//							fineTuning_2 = true;
//							finalCheckEverything  = 6;
//							acheivedSoft = 0;
//							acheivedHard = 0;
//							channelIgnoreHard[0] = channelIgnoreHard[1] = channelIgnoreHard[2] = 1;
//							goto label1;
//
//						}
//						break;
//					}
//					HAL_GPIO_WritePin(GPIOI,GPIO_PIN_6,GPIO_PIN_RESET); //Led ON
//					HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_RESET); //RELAY Led ON
//				}/*For Loops ends here*/
//				dataReceivingProcess();
//				if(!acheivedHard)
//				{
//					int j = 0;
//					while (j<3)
//					{
//						lc[j].readLoadValue = read_daqRs485(j+1);
//						if((lc[j].readLoadValue >= hardArray[j]- dynamicData) &&
//						   (lc[j].readLoadValue <= hardArray[j]+ dynamicData))
//						{
//							channelIgnoreHard[j] = false;
//							counter--;
//						}
//						else
//						{
//							channelIgnoreHard[j] = true;
//						}
//						j++;
//					} /*Nested while loop ends here*/
//					if(counter != 0)
//					{
//						counter = 3;
//					}
//				}
//
//			} /*While Loop ends here*/
//			break;
//		}/*Case for hardsupports Tuning*/
//		}/*Switch Ending*/
//	}/*mainTrue While Loop Ends here*/
//}




/*
 * finalCheckEverything = 9;
						for(i=0;i<9;i++)
						{
							lc[i].readLoadValue = read_daqRs485(i+1);
							if((lc[i].readLoadValue >= valueOfAll[i] - 71) &&
							  (lc[i].readLoadValue <=  valueOfAll[i] + 71))
							{
								finalCheckEverything--;
							}
						}
						if(!finalCheckEverything)
						{
							mainTrue = false;
							break;
						}
						else
						{
							finalCheckEverything = 9;
							acceleration = FINETUNING_TWO;
							channelIgnoreHard[0] = channelIgnoreHard[1] = channelIgnoreHard[2] = 1 ;
							fineTuning_2 = true;
							hardTuning = false;
							break;*/
