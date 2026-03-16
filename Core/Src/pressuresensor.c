#include <main.h>
#include "pressuresensor.h"
#include "Board.h"
#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_adc.h"

DAQ_portpin_t PS_PGA_gain_pp[2] = {{GPIOG,GPIO_PIN_12},{GPIOG,GPIO_PIN_13}};
extern ADC_HandleTypeDef hadc3;;
void configure_PGA()
{
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_12, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_13, GPIO_PIN_SET);

}

uint16_t getPressureSensorReading(int chNum)
{
	uint8_t val = 0,retry_count=0;
	uint32_t sum = 0;
	uint16_t result = 0;
   //configure the gain factor
   //configure_PGA(chNum);


	// ensure that the mux is enabled

	HAL_GPIO_WritePin(PS_Mux_Enable.portnum, PS_Mux_Enable.portpin, GPIO_PIN_SET);

	//uint8_t check = 0;
	chNum = chNum-1;

	val= (chNum) &(0X01<<3);
	HAL_GPIO_WritePin(GPIOH,SINGLEENDED_MUX_EN_Pin,SET);   //Single Ended multiplexer     channel15//changed as set and adc to as.
	if(val)
	{
	HAL_GPIO_WritePin(GPIOH,PS_AS3_Pin,SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOH,PS_AS3_Pin,RESET);
	}
	val= (chNum) &(0X01<<2);
	if(val)
	{
		HAL_GPIO_WritePin(GPIOI,PS_AS2_Pin,SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOI,PS_AS2_Pin,RESET);
	}
	val= (chNum) &(0X01<<1);
	if(val)
	{
		HAL_GPIO_WritePin(GPIOI,PS_AS1_Pin,SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOI,PS_AS1_Pin,RESET);
	}
	val= (chNum) &(0X01);
	if(val)
	{
		HAL_GPIO_WritePin(GPIOI,PS_AS0_Pin,SET);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOI,PS_AS0_Pin,RESET);
	}


	HAL_Delay(10);

	//##- Start the conversion process ##/

		while (retry_count < 50)       //remove while(1) no need
		{
			//## Wait for the end of conversion ##/
			/*  For simplicity reasons, this example is just waiting till the end of the
	          conversion, but application may perform other tasks while conversion
	          operation is ongoing. */
			if (HAL_ADC_Start(&hadc3) != HAL_OK)
			{
				Error_Handler();
				return -1;
			}
			if (HAL_ADC_PollForConversion(&hadc3, HAL_MAX_DELAY) == HAL_OK)
			{
				/* ADC conversion completed */
				//## Get the converted value of regular channel  ##/
				//PS_values[chNum] = HAL_ADC_GetValue(&hadc2);
				uint16_t value =  HAL_ADC_GetValue(&hadc3);
				sum = sum + value;
				retry_count++;
			}
			else
			{
				/* End Of Conversion flag not set on time */
				Error_Handler();
				return -1;
			}
			HAL_ADC_Stop(&hadc3);
		} // end while
		//lc[chNum - 1].readPsValue = (sum/retry_count) - 999;
		result = (sum/retry_count) - 999;

		HAL_GPIO_WritePin(GPIOH,PS_AS3_Pin,SET);   //changing to 14 channel to
		HAL_GPIO_WritePin(GPIOI,PS_AS2_Pin,SET);
		HAL_GPIO_WritePin(GPIOI,PS_AS1_Pin,RESET);
		HAL_GPIO_WritePin(GPIOI,PS_AS0_Pin,SET);

		return result;  //adc value is returned

	//}

}




