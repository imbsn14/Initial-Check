#include "closeLoop.h"
/*Declaring/Defining the Global Variables*/
chGrpInfo grp[9];
grpPart partitions;
counter counters;
flag flags;
int groupIndex = 0;
uint8_t gpFlag = 1;
volatile uint8_t phaseStatusId;
volatile uint8_t phaseGroup;
static uint8_t fineOneFlag = 1;
static uint8_t fineTwoFlag = 1;
static uint8_t chCountFlag = 1;
static uint8_t clOneTime = 1;
static uint8_t hardOnce = 1;
volatile uint8_t hardTuningFlag = 0;
void groupPartition (uint8_t *buff)
{
	if(gpFlag)
	{
		partitions.offset = START_OF_IDX;
		partitions.noOfGroups = buff[partitions.offset++];
		partitions.limitForSoft = partitions.hsStrIdx = partitions.noOfGroups - 3;
		partitions.hsEndIdx = partitions.noOfGroups;
		for(partitions.index = 0; partitions.index<partitions.limitForSoft; partitions.index++)
		{
			int i=0;
			grp[partitions.index].chCount = buff[partitions.offset++];
			if(chCountFlag)
				counters.totalSoftCount += grp[partitions.index].chCount;
			memset(counters.channelSoftIgnore, 1, 22);
			for(int j=0; j<grp[partitions.index].chCount; j++)
			{
				grp[partitions.index].channels[j] = buff[partitions.offset];
				counters.ssChannelNums[counters.totSsChIdx++] = buff[partitions.offset++];
			}
			while(i<4)/*It'll take 4 sets of Rate,Aim,Tolerance*/
			{
				memcpy(&grp[partitions.index].rate[i],&buff[partitions.offset], 4);  partitions.offset += 4;
				memcpy(&partitions.aimuData, &buff[partitions.offset], 4);           partitions.offset += 4;
				grp[partitions.index].aim[i]                                       = ((uint16_t)((partitions.aimuData/9.81)*1000));
				memcpy(&partitions.toluData, &buff[partitions.offset], 4);           partitions.offset += 4;
				grp[partitions.index].tolerence[i]                                 = ((uint16_t)((partitions.toluData/9.81)*1000));
				i++;
			}
		}
		chCountFlag = 0;
		for(; partitions.index< partitions.hsEndIdx; partitions.index++)
		{
			grp[partitions.index].linkChCount = buff[partitions.offset++];
			memset(counters.channelHardIgnore, 1, 3);
			for(int j=0; j<grp[partitions.index].linkChCount; j++)
			{
				grp[partitions.index].linkCh[j] = buff[partitions.offset++];
			}

			memcpy(&grp[partitions.index].hardRate,&buff[partitions.offset], 4); partitions.offset += 4;
			memcpy(&partitions.aimuData, &buff[partitions.offset], 4);			 partitions.offset += 4;
			grp[partitions.index].hardAim                                        = ((uint16_t)((partitions.aimuData/9.81)*1000));
			memcpy(&partitions.toluData, &buff[partitions.offset], 4);           partitions.offset += 4;
			grp[partitions.index].hardTolu                                       = ((uint16_t)((partitions.toluData/9.81)*1000));
		}
	}
}

void closeLoopAlgorithm()
{
	if(clOneTime)
	{
		clOneTime = 0;
		flags.mainWhileTrue = 1, flags.initFlag = 1, flags.acc = INIT_FINAL;
		flags.acheiveHard = 0;
		counters.hardCounter = 3;
		short data;
		while(flags.mainWhileTrue)
		{
			switch(flags.acc)
			{
			case INIT_FINAL:
			{
				/*(A) group*/
				for(int i=0; i<partitions.noOfGroups-3; i++) /*Groups*/  /*-1 I HAVE TO ADD*/
				{
					counters.goalToAcheive = grp[i].chCount;
					/*Condition for Initial Pressure thing*/
					while(flags.initFlag)
					{
						phaseStatusId = 1; /*Change it to 1 later*/
						phaseGroup = i+1;
						for(int j=0; j < grp[i].chCount; j++)  /*Channels*/ /*As per channel count traverse fully.*/
						{
							volatile short tempData = read_daqRs485(grp[i].channels[j]);
							lc[(grp[i].channels[j])-1].readLoadValue = tempData;

							if(counters.channelSoftIgnore[(grp[i].channels[j])-1] &&
									tempData >= grp[i].aim[INIT_PRESS_IDX] - grp[i].tolerence[INIT_PRESS_IDX])
							{
								counters.channelSoftIgnore[(grp[i].channels[j])-1] = 0;
								lc[(grp[i].channels[j])-1].multiFactor -= grp[i].rate[INIT_PRESS_IDX]; /*initial pressure changes done*/
								lc[(grp[i].channels[j])-1].dacCode = calculateDacCode(lc[(grp[i].channels[j])-1].multiFactor);
								counters.goalToAcheive--;
							}
							if(counters.channelSoftIgnore[(grp[i].channels[j])-1])
							{
								lc[(grp[i].channels[j])-1].multiFactor += grp[i].rate[INIT_PRESS_IDX];; /*initial pressure changes done*/
								data = calculateDacCode(lc[(grp[i].channels[j])-1].multiFactor);
								lc[(grp[i].channels[j])-1].dacCode = data;
								start_dac_conversion(grp[i].channels[j], data);
							}
							if(!counters.goalToAcheive)
							{
								/*i means group and j means channels*/
								if(i < partitions.noOfGroups-3)
								{
									phaseStatusId = 2; /*Initial or Final*/
									phaseGroup = i+1;
									flags.initFlag =  0;/*!flags.initFlag;*/
									flags.finalFlag = 1;/*!flags.finalFlag;*/
									memset(counters.channelSoftIgnore,1,22);
									counters.goalToAcheive = grp[i].chCount; // Changes done
									break;
								}
							}
						}/*(C) F_Loop ends here*/
						dataReceivingProcess();
					}/* (B) Initial Flag while loop ends here*/
	/*------------------------------------------------------------------------------------------------------------------------------------------------*/
					/*Final Flag's while starts here*/
					while(flags.finalFlag)
					{
						for(int j=0; j< grp[i].chCount; j++)
						{
							volatile short tempData = read_daqRs485(grp[i].channels[j]);
							lc[(grp[i].channels[j])-1].readLoadValue = tempData;

							if(counters.channelSoftIgnore[(grp[i].channels[j])-1] &&
									tempData >= grp[i].aim[FINAL_PRESS_IDX] - grp[i].tolerence[FINAL_PRESS_IDX]) /*Initial pressure changed*/
							{
								counters.channelSoftIgnore[(grp[i].channels[j])-1] = 0;
								lc[(grp[i].channels[j])-1].multiFactor -= grp[i].rate[FINAL_PRESS_IDX]; /*Initial pressure changed*/
								lc[(grp[i].channels[j])-1].dacCode = calculateDacCode(lc[(grp[i].channels[j])-1].multiFactor);
								counters.goalToAcheive--; /*changes needed*/
							}/*1st if condition ends here*/

							if(counters.channelSoftIgnore[(grp[i].channels[j])-1])
							{
								lc[(grp[i].channels[j])-1].multiFactor += grp[i].rate[FINAL_PRESS_IDX];
								data = calculateDacCode(lc[(grp[i].channels[j])-1].multiFactor);
								lc[(grp[i].channels[j])-1].dacCode = data;
								start_dac_conversion(grp[i].channels[j], data);
							}/*2nd if condition ends here*/
							if(!counters.goalToAcheive)
							{
								if(i < partitions.limitForSoft-1) /*changes done*/
								{
									flags.initFlag = 1;
									flags.finalFlag = 0;
									memset(counters.channelSoftIgnore,1,22);
									break;
								}
								else
								{
									flags.acc = FINE_ONE;
									flags.finalFlag = 0;
									flags.fineTuning1 = 1;
									//								flags.hardTuning = 1;
									memset(counters.channelSoftIgnore,1,22);
									break;
								}
							}/*3rd if condition ends here*/
						}/* (C) nested for loop ends here*/
						dataReceivingProcess();
					}/* (B) nested while loop ends here*/
				}/* (A) Groups for loop ends here*/
				break;
			}/*Initial_Final Case ends here*/
			case FINE_ONE:
			{

				while(flags.fineTuning1)
				{
					if(fineOneFlag)
					{
						counters.goalToAcheive = counters.totalSoftCount;
						fineOneFlag = 0;
					}
					for(int i=0; i<partitions.noOfGroups-3; i++) /*This's for groups*/
					{
						phaseStatusId = 3;
						phaseGroup = i+1;
						for(int j=0; j< grp[i].chCount; j++)
						{
							volatile short tempData = read_daqRs485(grp[i].channels[j]);
							lc[(grp[i].channels[j])-1].readLoadValue = tempData;
							if(counters.channelSoftIgnore[(grp[i].channels[j])-1] &&
									(tempData >= grp[i].aim[FINE_ONE_IDX] - grp[i].tolerence[FINE_ONE_IDX]))
							{
								counters.channelSoftIgnore[(grp[i].channels[j])-1] = 0;
								counters.goalToAcheive--;
							}
							if(counters.channelSoftIgnore[(grp[i].channels[j])-1])
							{
								lc[(grp[i].channels[j])-1].multiFactor += grp[i].rate[FINE_ONE_IDX];
								data = calculateDacCode(lc[(grp[i].channels[j])-1].multiFactor);
								lc[(grp[i].channels[j])-1].dacCode = data;
								start_dac_conversion(grp[i].channels[j], data);
							}
						}/*Channel Loop*/
						dataReceivingProcess();
					}/*Group loop*/
					if(!counters.goalToAcheive)
					{
						memset(counters.channelSoftIgnore,1,22);
						flags.fineTuning1 = 0;
						flags.fineTuning2 = 1;
						flags.acc = FINE_TWO;

						break;
					}
				}
				break;
			}/*Fine One case ends here*/
			case FINE_TWO:
			{
				label1:
				while(flags.fineTuning2)
				{
					if(fineTwoFlag)
					{
						counters.goalToAcheive = counters.totalSoftCount;
						fineTwoFlag = 0;
					}
					for(int i=0; i<partitions.noOfGroups-3; i++) /*Groups*/
					{
						phaseStatusId = 4;
						phaseGroup = i+1;
						for(int j=0; j<grp[i].chCount; j++) /*Channels*/
						{
							volatile short tempData = read_daqRs485(grp[i].channels[j]);
							lc[(grp[i].channels[j])-1].readLoadValue = tempData;

							if(counters.channelSoftIgnore[(grp[i].channels[j])-1] &&
									tempData >= grp[i].aim[FINE_TWO_IDX] - grp[i].tolerence[FINE_TWO_IDX] &&
									tempData <= grp[i].aim[FINE_TWO_IDX] + grp[i].tolerence[FINE_TWO_IDX])
							{
								counters.channelSoftIgnore[(grp[i].channels[j])-1] = 0;
							}
							if(tempData <= grp[i].aim[FINE_TWO_IDX] - grp[i].tolerence[FINE_TWO_IDX] &&
									counters.channelSoftIgnore[(grp[i].channels[j])-1])
							{
								lc[(grp[i].channels[j])-1].multiFactor += grp[i].rate[FINE_TWO_IDX];
								data = calculateDacCode(lc[(grp[i].channels[j])-1].multiFactor);
								start_dac_conversion(grp[i].channels[j], data);
							}
							if(tempData >= grp[i].aim[FINE_TWO_IDX] + grp[i].tolerence[FINE_TWO_IDX] &&
									counters.channelSoftIgnore[grp[i].channels[j]-1])
							{
								lc[(grp[i].channels[j])-1].multiFactor -= grp[i].rate[FINE_TWO_IDX];
								data = calculateDacCode(lc[(grp[i].channels[j])-1].multiFactor);
								start_dac_conversion(grp[i].channels[j], data);
							}
						}
						dataReceivingProcess();
					}
					if(!counters.goalToAcheive)
					{
						memset(counters.channelSoftIgnore,1,22);
						flags.acheiveSoft = 0;
						if(flags.hardExcluded)
						{
							phaseStatusId = 6;
							flags.acc = FINE_TWO;
							fineTwoFlag = 1;
							dataReceivingProcess();
							goto label1;
						}
						flags.acc = HARD_TUNE;
						if(hardOnce)
						{
							hardTuningFlag = 1;
							hardOnce = 0;
						}
						counters.hardCounter = 3;
						flags.fineTuning2 = 0;
						break;
					}
					if(!flags.acheiveSoft)
					{
						for(int i=0; i< partitions.noOfGroups -3; i++) /*Groups*/
						{
							for(int j=0; j<grp[i].chCount; j++) /*Channels*/
							{
								volatile short tempData = read_daqRs485(grp[i].channels[j]);
								lc[grp[i].channels[j]-1].readLoadValue = tempData;

								if(tempData >= grp[i].aim[FINE_TWO_IDX] - grp[i].tolerence[FINE_TWO_IDX] &&
										tempData <= grp[i].aim[FINE_TWO_IDX] + grp[i].tolerence[FINE_TWO_IDX])
								{
									counters.channelSoftIgnore[grp[i].channels[j]-1] = 0;
									counters.goalToAcheive--;
								}
								else
								{
									counters.channelSoftIgnore[grp[i].channels[j]-1] = 1;
								}
							}
						}
						if(counters.goalToAcheive != 0)
						{
							counters.goalToAcheive = counters.totalSoftCount;
						}
					} /*Achieve soft if condition ends here*/

				}/*Fine tuning 2 While loop ends here*/
				break;
			}
			case HARD_TUNE:
			{
				label2:
				while(hardTuningFlag)
				{
					/*i is for lc[] arrays*/
					/*j is for grp[] arrays*/

					for(int i=0,j=partitions.hsStrIdx; i<3; i++,j++)  /*Groups*/
					{
						phaseStatusId = 5;
						phaseGroup = j+1;
						dataReceivingProcess();
						volatile short tempData = read_daqRs485(i+1);
						lc[i].readLoadValue = tempData;
						if(counters.channelHardIgnore[i] &&
								lc[i].readLoadValue >= grp[j].hardAim - grp[j].hardTolu &&
								lc[i].readLoadValue <= grp[j].hardAim + grp[j].hardTolu)	// Changes done
						{
							counters.channelHardIgnore[i] = 0;
						}
						if(counters.channelHardIgnore[i])
						{
							switch(i)
							{
							case 0:
							{
								if(lc[i].readLoadValue < grp[j].hardAim)
								{
									for(int k=0; k<grp[j].linkChCount; k++)
									{
										lc[grp[j].linkCh[k]-1].multiFactor -= grp[j].hardRate;
										short data = calculateDacCode(lc[grp[j].linkCh[k]-1].multiFactor);
										lc[grp[j].linkCh[k]-1].dacCode = data;
										start_dac_conversion(grp[j].linkCh[k], data);
									}
								}
								else
								{
									for(int k=0; k<grp[j].linkChCount; k++)
									{
										lc[grp[j].linkCh[k]-1].multiFactor += grp[j].hardRate;
										short data = calculateDacCode(lc[grp[j].linkCh[k]-1].multiFactor);
										lc[grp[j].linkCh[k]-1].dacCode = data;
										start_dac_conversion(grp[j].linkCh[k], data);
									}
								}
								break;
							}/*Case 0 Switch ends here*/
							case 1:
							{
								if(lc[i].readLoadValue < grp[j].hardAim)
								{
									for(int k=0; k<grp[j].linkChCount; k++)
									{
										lc[grp[j].linkCh[k]-1].multiFactor -= grp[j].hardRate;
										short data = calculateDacCode(lc[grp[j].linkCh[k]-1].multiFactor);
										lc[grp[j].linkCh[k]-1].dacCode = data;
										start_dac_conversion(grp[j].linkCh[k], data);
									}
								}
								else
								{
									for(int k=0; k<grp[j].linkChCount; k++)
									{
										lc[grp[j].linkCh[k]-1].multiFactor += grp[j].hardRate;
										short data = calculateDacCode(lc[grp[j].linkCh[k]-1].multiFactor);
										lc[grp[j].linkCh[k]-1].dacCode = data;
										start_dac_conversion(grp[j].linkCh[k], data);
									}
								}
								break;
							}/*Case 1 Switch ends here*/
							case 2:
							{
								if(lc[i].readLoadValue < grp[j].hardAim)
								{
									for(int k=0; k<grp[j].linkChCount; k++)
									{
										lc[grp[j].linkCh[k]-1].multiFactor -= grp[j].hardRate;
										short data = calculateDacCode(lc[grp[j].linkCh[k]-1].multiFactor);
										lc[grp[j].linkCh[k]-1].dacCode = data;
										start_dac_conversion(grp[j].linkCh[k], data);
									}
								}
								else
								{
									for(int k=0; k<grp[j].linkChCount; k++)
									{
										lc[grp[j].linkCh[k]-1].multiFactor += grp[j].hardRate;
										short data = calculateDacCode(lc[grp[j].linkCh[k]-1].multiFactor);
										lc[grp[j].linkCh[k]-1].dacCode = data;
										start_dac_conversion(grp[j].linkCh[k], data);
									}
								}
								break;
							}/*Case 2 Switch ends here*/

							}/*Nested switch ends here*/

						}/*Driving*/
						if(!counters.hardCounter)
						{
							int idx = 0;
							flags.acheiveHard = 0;
							counters.finalCheckEverything = counters.totalSoftCount;
							for(int i=0;i<partitions.noOfGroups -3;i++)
							{
								for(int j=0; j<grp[i].chCount;j++)
								{
									lc[counters.ssChannelNums[idx]-1].readLoadValue = read_daqRs485(counters.ssChannelNums[idx]);
									volatile short tempData = lc[counters.ssChannelNums[idx]-1].readLoadValue;
									if((lc[counters.ssChannelNums[idx]-1].readLoadValue >=  grp[i].aim[3]- 70) &&
											lc[counters.ssChannelNums[idx]-1].readLoadValue <=  grp[i].aim[3]+ 70)
									{
										counters.finalCheckEverything--;
									}
									idx++;
								}
							}

							if(counters.finalCheckEverything == 0)
							{
								flags.hardTuning = 1;
								counters.finalCheckEverything = counters.totalSoftCount;
								memset(counters.channelSoftIgnore,1,22);
								memset(counters.channelHardIgnore,1,3);
								counters.hardCounter = 3;
								goto label2;
							}
							if(counters.finalCheckEverything != 0)
							{
								flags.fineTuning2 = 1;
								flags.hardTuning = 0;
								counters.finalCheckEverything = counters.totalSoftCount;
								memset(counters.channelSoftIgnore,1,22);
								memset(counters.channelHardIgnore,1,3);
								fineTwoFlag = 1;
								flags.acc = FINE_TWO;
								hardOnce = 1;
								goto label1;
							}


						}/*Final if condition for Hard Tuning case*/
					}/*Main For loop for controlling the Hard supports*/
					if(!flags.acheiveHard)
					{
						/*1. Checking the soft supports*/
						int j=0;
						int k = partitions.hsStrIdx;
						while(j<3)
						{
							lc[j].readLoadValue = read_daqRs485(j+1);
							if((lc[j].readLoadValue >= grp[k].hardAim - grp[k].hardTolu) &&
									(lc[j].readLoadValue <= grp[k].hardAim + grp[k].hardTolu))
							{
								counters.channelHardIgnore[j] = 0;
								counters.hardCounter--;
							}
							else
							{
								counters.channelHardIgnore[j] = 1;
							}
							j++; k++;
						}/*Nested While ends here*/
						if(counters.hardCounter != 0)
						{
							counters.hardCounter = 3;
						}
					}

				}/*While flag for Hard tuning*/
				break;
			}/*Hard Tuning case ends here*/
			}/*Switch case Ends here*/
		}/*Main while ends here*/
	}/*If condition ends here*/
}/*Function ends here*/


short calculateDacCode(double setLoad)  //N->Daccode
{
	short dacCode = 43.0428 * (setLoad + 30.234);
//    short dacCode = ((setLoad + 30.24116)*65536)/(10*152.25776)  ;  //converting weight into DAC code
	return dacCode;
}

double calculateDacToNewton(double codeValue) /*Convert Dac -> Newton*/
{
	double retval = (codeValue / 43.0428) - 30.234;
	return retval;
}

float gramsToNewton(uint16_t value)
{
	float finalVal = (value / 1000) * 9.81;
	return finalVal;

}
double goalValue90(double setLoad)
{
	double goal90 = (90 / 100) * setLoad;
	return goal90;
}
void dataReceivingProcess()
{
	int counter = 0;
	while (counter < 7 )
	{
		HAL_Delay(500);
		handlingHostPackets();
		counter++;
	}
}

void DacClShutDown()
{
	uint8_t shutDownCounter = counters.totalSoftCount;
	memset(counters.channelSoftIgnore,1,22);
	while(shutDownCounter)
	{
		for(int i=0; i< partitions.noOfGroups-3; i++)
		{
			for(int j=0; j<grp[i].chCount; j++)
			{
				volatile short akmr = read_daqRs485(grp[i].channels[j]);
				lc[grp[i].channels[j]-1].readLoadValue = akmr;
				if(akmr > 100 && counters.channelSoftIgnore[grp[i].channels[j]-1])
				{
					float bala = lc[grp[i].channels[j]-1].multiFactor - 5;
					lc[grp[i].channels[j]-1].multiFactor = bala;
					lc[grp[i].channels[j]-1].setLoadValue = calculateDacCode(bala);
					if(lc[grp[i].channels[j]-1].multiFactor < -24.0)
					{
						counters.channelSoftIgnore[grp[i].channels[j]-1] = 0;
						float abi = calculateDacCode(-30.234);
						start_dac_conversion(grp[i].channels[j], abi);
						shutDownCounter--;
					}
					else
						start_dac_conversion(grp[i].channels[j], lc[grp[i].channels[j]-1].setLoadValue);
					HAL_Delay(1000);
				}
				else if(akmr < 100 && counters.channelSoftIgnore[grp[i].channels[j]-1])
				{
					float abi = -30.234;
					lc[grp[i].channels[j]-1].setLoadValue = calculateDacCode(abi);
					start_dac_conversion(grp[i].channels[j], lc[grp[i].channels[j]-1].setLoadValue);
					counters.channelSoftIgnore[grp[i].channels[j]-1] = 0;
					shutDownCounter--;
					HAL_Delay(500);
				}
			}
		}
	}
}
