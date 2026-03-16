  #include "stdio.h"
#include "stm32h7xx_hal.h"
#include "dac81416.h"
#include "board.h"
#include "dac_spi_comm.h"
#include "DAQ_Selftest.h"
#include "daq_uart_drivers.h"
#include "pressuresensor.h"
#include "stdint.h"
#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_uart.h"
#include "system_stm32h7xx.h"
#include <string.h>
#include <main.h>

extern UART_HandleTypeDef huart5;
extern UART_HandleTypeDef huart7;
extern UART_HandleTypeDef huart8;
extern ADC_HandleTypeDef hadc1;
extern ADC_HandleTypeDef hadc3;

void DAC_shutdown();


int selftest_dac_adc()
{
	uint32_t start_tick, elapsed_time;

	uint16_t adcValue1 = 0,adcValue2 = 0;
	//HAL_GPIO_WritePin(GPIOG, DAC_RESET_Pin, SET);
	//HAL_GPIO_WritePin(GPIOG,  DAC_CLR_Pin, SET);
	uint8_t pin_state = 0;

	HAL_GPIO_WritePin(GPIOJ,Out_dis_Current_Pin,RESET);   //V-I convertor
	pin_state = HAL_GPIO_ReadPin(GPIOD,EF_Current_IC_Pin);  //read error occur in ic or not

	HAL_GPIO_WritePin(GPIOH,SP4T_EN_Pin,SET);
	HAL_GPIO_WritePin(GPIOH,SP4T_A1_Pin,RESET);      //SP4T_pins  channel1
	HAL_GPIO_WritePin(GPIOH,SP4T_A0_Pin,RESET);



	/* ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- */

	/* -------------------1st Step------------------------------------------- */
	HAL_GPIO_WritePin(GPIOG,Amp_PS_G1_Pin,RESET);    //gain factor
	HAL_GPIO_WritePin(GPIOG,Amp_PS_G0_Pin,SET);

	HAL_GPIO_WritePin(GPIOH,SINGLEENDED_MUX_EN_Pin,SET);   //Single Ended multiplexer     channel15//changed as set and adc to as.
	HAL_GPIO_WritePin(GPIOH,PS_AS3_Pin,SET);
	HAL_GPIO_WritePin(GPIOI,PS_AS2_Pin,SET);
	HAL_GPIO_WritePin(GPIOI,PS_AS1_Pin,SET);
	HAL_GPIO_WritePin(GPIOI,PS_AS0_Pin,RESET);
	HAL_Delay(10);

	HAL_Delay(10);
	DAC81416_write_register(DAC13_REG,0xE777);
	HAL_Delay(20);
	//adcValue1 = getPressureSensorReading(15);


	start_tick = HAL_GetTick();
	HAL_Delay(10);
	// Start ADC Conversion
	HAL_ADC_Start(&hadc3);
	// Wait for conversion to complete
	if (HAL_ADC_PollForConversion(&hadc3, HAL_MAX_DELAY) == HAL_OK) {
		// Read the ADC value
		adcValue1 = HAL_ADC_GetValue(&hadc3);   //(47403) need hardware testing to confirm
	}

	adcValue1 = adcValue1 - 999;
	// Stop the ADC
	HAL_ADC_Stop(&hadc3);

	elapsed_time = HAL_GetTick() - start_tick;

	//HAL_Delay(100); // Delay for 100 ms

	/* -------------------2nd Step------------------------------------------- */



	HAL_GPIO_WritePin(GPIOH,SP4T_A1_Pin,RESET);      //SP4T_pins  channel2
	HAL_GPIO_WritePin(GPIOH,SP4T_A0_Pin,SET);

	// Below code edited by hardware team

	HAL_GPIO_WritePin(GPIOH,PS_AS3_Pin,SET);  //channel16
	HAL_GPIO_WritePin(GPIOI,PS_AS2_Pin,SET);
	HAL_GPIO_WritePin(GPIOI,PS_AS1_Pin,SET);
	HAL_GPIO_WritePin(GPIOI,PS_AS0_Pin,SET);
	HAL_Delay(10);

	DAC81416_write_register(DAC13_REG,0x8000);
	HAL_Delay(10);

	// Start ADC Conversion
	HAL_ADC_Start(&hadc3);
	// Wait for conversion to complete
	if (HAL_ADC_PollForConversion(&hadc3, HAL_MAX_DELAY) == HAL_OK) {
		// Read the ADC value
		adcValue2 = HAL_ADC_GetValue(&hadc3);          //(26214) need hardware testing to confirm
	}
	adcValue2 = adcValue2 - 999;
	// Stop the ADC
	HAL_ADC_Stop(&hadc3);
	HAL_Delay(100);

	if(!pin_state)
	{
		HAL_UART_Transmit(&huart5, "EF_Current_IC_Pin FAILED", 24, 1000);
		return -1;
	}
	else
	{
		HAL_UART_Transmit(&huart5, "EF_Current_IC_Pin OK", 20, 1000);
	}


	if((adcValue1 <= (47403 + 400)) && (adcValue1 >= (47403 - 400)))
	{
		HAL_UART_Transmit(&huart5, "ADC_DAC CHANNEL15 SUCCESS", 8+17, 1000);
	}
	else
	{
		HAL_UART_Transmit(&huart5, "ADC_DAC CHANNEL15 Failed", 8+16, 1000);
		return -1;
	}


	if((adcValue2 <= (26214+400)) && (adcValue2 >= (26214-400)))
	{
		HAL_UART_Transmit(&huart5, "ADC_DAC CHANNEL16 SUCCESS", 8+17, 1000);

	}
	else
	{
		HAL_UART_Transmit(&huart5, "ADC_DAC CHANNEL16 Failed", 8+16, 1000);
		return -1;
	}

	return 0;

}

int selftest_rs485()
{
	uint8_t tDataU7[15]={"12345678901234"};
	uint8_t tDataU8[15]={"Tamopahaa Tech"};

	HAL_GPIO_WritePin(RS485_SLR_GPIO_Port,RS485_SLR_Pin,RESET);

	HAL_GPIO_WritePin(GPIOG,RS485_DPDT_OUT_D_Pin,RESET);
	HAL_GPIO_WritePin(GPIOJ,RS485_DPDT_SEL_Pin,SET);

	HAL_GPIO_WritePin(GPIOF,RS485_DE_Pin,SET);  //NEW
	HAL_GPIO_WritePin(GPIOD,RS485_DE_selftest_Pin,RESET); //NEW

	uint8_t rDataU7[14]={0},rDataU8[15]={0};


	HAL_UART_Transmit(&huart7, tDataU7, 15, HAL_MAX_DELAY);
	HAL_Delay(1);
	/* Receiving from Uart7 to Uart 8 */
	HAL_UART_Receive (&huart8, rDataU8, 15, HAL_MAX_DELAY);
	HAL_Delay(1);

	huart7.Instance->CR1 &= ~USART_CR1_UE;          //disabling uart7
	huart8.Instance->CR1 &= ~USART_CR1_UE;          //disabling uart8

	HAL_GPIO_WritePin(GPIOF,RS485_DE_Pin,RESET);
	HAL_GPIO_WritePin(GPIOD,RS485_DE_selftest_Pin,SET);


	huart7.Instance->CR1 |= USART_CR1_UE;  //enabling uart7
	huart8.Instance->CR1 |= USART_CR1_UE;  //enabling uart8

	HAL_UART_Transmit(&huart8, tDataU8, 15, HAL_MAX_DELAY);
	HAL_Delay(1);
	/* Receiving from Uart8 to Uart 7 */
	HAL_UART_Receive(&huart7, rDataU7, 15, HAL_MAX_DELAY);
	HAL_Delay(1);


	if(!memcmp( rDataU8, tDataU7, 15))
	{
		HAL_UART_Transmit(&huart5, "UART7 TO UART8 SUCCESSFULL", 15, HAL_MAX_DELAY);
	}
	else
	{
		HAL_UART_Transmit(&huart5, "UART7 TO UART8 FAILED", 15, HAL_MAX_DELAY);
		return -1;
	}
	if(!memcmp( rDataU7, tDataU8, 15))
	{
		HAL_UART_Transmit(&huart5, "UART8 TO UART7 SUCCESSFULL", 15, HAL_MAX_DELAY);
	}
	else
	{
		HAL_UART_Transmit(&huart5, "UART8 TO UART7 FAILED", 15, HAL_MAX_DELAY);
		return -1;
	}
	return 0;

}



int differential_path()
{
	uint16_t adcValue1=0,adcValue2=0;
	HAL_GPIO_WritePin(GPIOF,GPIO_PIN_1,RESET);  //G0 Gain setting of PGA1
	HAL_GPIO_WritePin(GPIOF,GPIO_PIN_2,RESET);  //G1
	HAL_GPIO_WritePin(GPIOI,GPIO_PIN_12,SET);  //G2
	HAL_GPIO_WritePin(GPIOI,GPIO_PIN_13,RESET);  //G3
	HAL_GPIO_WritePin(GPIOI,GPIO_PIN_14,RESET);  //G4

	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,RESET); //G0 Gain setting of PGA2
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_2,RESET); //G1

	HAL_Delay(100);

	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_3,RESET);     //MUX ENABLE //CHANNEL14
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_4,SET);  //AD3
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_5,SET); //AD2
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_6,RESET); //AD1
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_7,SET);  //AD0
	HAL_Delay(1000);

	//CHANNEL15
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_3,RESET);   //MUX ENABLE
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_4,SET);   //AD3
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_5,SET);   //AD2
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_6,SET);   //AD1
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_7,RESET);  //AD0

	HAL_Delay(1000);
	HAL_ADC_Start(&hadc1);

	// Wait for conversion to complete
	if (HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY) == HAL_OK) {
		// Read the ADC value
		adcValue1 = HAL_ADC_GetValue(&hadc1);   //18350
	}

	adcValue1 = adcValue1 - 1037;
	// Stop the ADC
	HAL_ADC_Stop(&hadc1);

	HAL_Delay(100); // Delay for 100 ms

	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_3,RESET);     //MUX ENABLE //CHANNEL14
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_4,SET);  //AD3
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_5,SET); //AD2
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_6,RESET); //AD1
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_7,SET);  //AD0
	HAL_Delay(1000);


	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_3,RESET);   //CHANNEL16
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_4,SET);
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_5,SET);
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_6,SET);
	HAL_GPIO_WritePin(GPIOG,GPIO_PIN_7,SET);

	HAL_Delay(100);
		HAL_ADC_Start(&hadc1);

		// Wait for conversion to complete
		if (HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY) == HAL_OK) {
			// Read the ADC value
			adcValue2 = HAL_ADC_GetValue(&hadc1);    //47185
		}

		adcValue2 = adcValue2 - 1037;
		// Stop the ADC
		HAL_ADC_Stop(&hadc1);

	HAL_Delay(100); // Delay for 100 ms


	if((adcValue1 <= (17301 + 1000)) && (adcValue1 >= (17301 - 1000)))
	{
		HAL_UART_Transmit(&huart5, "differential_path CHANNEL15 OK", 18+12, 1000);

	}
	else
	{
		HAL_UART_Transmit(&huart5, "differential_path CHANNEL15 Failed", 18+16, 1000);
		return -1;
	}
	if((adcValue2 <= (44432+1000)) && (adcValue2 >= (44432-1000)))
	{
		HAL_UART_Transmit(&huart5, "differential_path CHANNEL16 OK", 18+12, 1000);
	}
	else
	{
		HAL_UART_Transmit(&huart5, "differential_path CHANNEL16 Failed", 18+16, 1000);
		return -1;
	}

		return 0;

}


int selftestPost(uint8_t* ack)
{
	ack[0] = !selftest_dac_adc();
	ack[1] = !selftest_rs485();
	ack[2] = !differential_path();

	ack[0] = ack[0] + 48;
	ack[1] = ack[1] + 48;
	ack[2] = ack[2] + 48;

	HAL_GPIO_WritePin(GPIOI,GPIO_PIN_6,GPIO_PIN_SET);
	for(int i=0;i<3;i++)
	{
		if(ack[i] != '1')
		{
			HAL_GPIO_WritePin(GPIOI,GPIO_PIN_6,GPIO_PIN_RESET);
		}
	}

	application_config();
	return 0;
}






















