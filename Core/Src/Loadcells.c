#include <main.h>
#include "stm32h7xx_hal.h"
#include "Loadcells.h"
#include "Board.h"

#include "stm32h7xx_hal_adc_ex.h"
#include "stm32h7xx_hal_adc.h"

//extern DAQ_portpin_t LC_PGA1_gain_pp[];

extern ADC_HandleTypeDef hadc1;

void configure_PGA1()
{

	HAL_GPIO_WritePin(GPIOF,GPIO_PIN_1, GPIO_PIN_SET);  //G0
	HAL_GPIO_WritePin(GPIOF,GPIO_PIN_2, GPIO_PIN_SET);  //G1
	HAL_GPIO_WritePin(GPIOI,GPIO_PIN_12, GPIO_PIN_SET);  //G2
	HAL_GPIO_WritePin(GPIOI,GPIO_PIN_13, GPIO_PIN_RESET);  //G3
	HAL_GPIO_WritePin(GPIOI,GPIO_PIN_14, GPIO_PIN_SET);  //G4
}

void configure_PGA2()
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1, GPIO_PIN_SET);  //G0
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_2, GPIO_PIN_RESET);  //G1

}


uint16_t getLoadCellReading(int chNum)
{
	int val = 0,retry_count=0;
	uint32_t sum = 0;
	uint16_t result = 0;
	GPIO_PinState error_status;

	//ADC_HandleTypeDef hadc1;

	// set gain values
//	configure_PGA1(chNum);
//	configure_PGA2(chNum);

	chNum = chNum-1;

	// ensure that the mux is enabled
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_3,RESET);   //MUX ENABLE
	val= (chNum) &(0X01<<3);
	// select the channel through the mux
	if(val)
	{
		HAL_GPIO_WritePin(GPIOG,GPIO_PIN_4,SET);   //AD3
	}
	else
	{
		HAL_GPIO_WritePin(GPIOG,GPIO_PIN_4,RESET);   //AD3
	}
	val= (chNum) &(0X01<<2);
	if(val)
	{
		HAL_GPIO_WritePin(GPIOG,GPIO_PIN_5,SET);   //AD2
	}
	else
	{
		HAL_GPIO_WritePin(GPIOG,GPIO_PIN_5,RESET);   //AD2
	}
	val= (chNum) &(0X01<<1);
	if(val)
	{
		HAL_GPIO_WritePin(GPIOG,GPIO_PIN_6,SET);   //AD1
	}
	else
	{
		HAL_GPIO_WritePin(GPIOG,GPIO_PIN_6,RESET);   //AD1
	}
	val= (chNum) &(0X01);
	if(val)
	{
		HAL_GPIO_WritePin(GPIOG,GPIO_PIN_7,SET);  //AD0
	}
	else
	{
		HAL_GPIO_WritePin(GPIOG,GPIO_PIN_7,RESET);  //AD0
	}


	HAL_Delay(10);


	//Check the error flag from PGA1

	error_status = HAL_GPIO_ReadPin(GPIOF, GPIO_PIN_3);

	//if error then write LC_values[chNum] as 0xFFFF and retutn -1

  //if(error_status== GPIO_PIN_SET)      //needs to check the gpio pin
  {
	  //lc[chNum - 1].readLoadValue = 0xFFFF;

	  //return -1;
  }

//  else
//  {
	  //hadc1.Instance = ADC1;
	  //##- Start the conversion process ##/


	  while (retry_count < 50)
	  {
		  if (HAL_ADC_Start(&hadc1) != HAL_OK)
		  {
			  /* Start Conversation Error */
			  Error_Handler();
			  return -1;
		  }
		  //## Wait for the end of conversion ##/
		  /*  For simplicity reasons, this example is just waiting till the end of the
	          conversion, but application may perform other tasks while conversion
	          operation is ongoing. */
		  if (HAL_ADC_PollForConversion(&hadc1,HAL_MAX_DELAY) == HAL_OK)
		  {
			  /* ADC conversion completed */
			  //## Get the converted value of regular channel  ##/
			  //			  uint32_t temp = HAL_ADC_GetValue(&hadc1);
			  //			  lc[chNum].read_load_value = (float) ((temp/ADC_MAX_VALUE) * ADC_VREF);
			  //lc[chNum].readLoadValue = HAL_ADC_GetValue(&hadc1);
			  uint16_t value = HAL_ADC_GetValue(&hadc1);
			  sum = sum + value;
			  retry_count++;
#ifdef DEBUG_INFO
			  //convert the formula and send that
			  //HAL_Transmit
#endif
			  //			  LC_values[chNum] = HAL_ADC_GetValue(&hadc1);//changes required
			  //			  lc[chNum].read_load_value = HAL_ADC_GetValue(&hadc1);
			  //break;
		  }
		  else
		  {
			  /* End Of Conversion flag not set on time */
			  Error_Handler();
			  return -1;
		  }
		  HAL_ADC_Stop(&hadc1);
	  } // end while
	  result = (sum/retry_count) - 1037;
	  //lc[chNum - 1].readLoadValue = (sum/retry_count) - 1037;

	  HAL_GPIO_WritePin(GPIOG,GPIO_PIN_3,RESET);     //MUX ENABLE //CHANNEL14
	  HAL_GPIO_WritePin(GPIOG,GPIO_PIN_4,SET);  //AD3
	  HAL_GPIO_WritePin(GPIOG,GPIO_PIN_5,SET); //AD2
	  HAL_GPIO_WritePin(GPIOG,GPIO_PIN_6,RESET); //AD1
	  HAL_GPIO_WritePin(GPIOG,GPIO_PIN_7,SET);  //AD0

  return result;

}




