#include "selftestPost.h"
#include "stm32h7xx_hal_gpio.h"
extern UART_HandleTypeDef huart1;

//int ST_GPIO_LED()
//{
//	GPIO_InitTypeDef GPIO_InitStruct = {0};
//
//	/* First we have to Enable our GPIO Ports */
//	/* This Port is for LED */
//	__HAL_RCC_GPIOI_CLK_ENABLE();
//
//	/*Configuring the GPIO settings for LED_SelfTest_SPDT */
//	GPIO_InitStruct.Pin = GPIO_PIN_5;
//	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
//	GPIO_InitStruct.Pull = GPIO_NOPULL;
//	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
//	HAL_GPIO_Init(GPIOI,&GPIO_InitStruct);
//
//	/* COnfiguring GPIO for LED ON/OFF COntrol */
//	GPIO_InitStruct.Pin = GPIO_PIN_6;
//	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;// Open-Drain mode
//	GPIO_InitStruct.Pull = GPIO_NOPULL;
//	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
//	HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);
//
//	/* We have to Low the PORT I-5 */
//	HAL_GPIO_WritePin(GPIOI,GPIO_PIN_5,GPIO_PIN_RESET);
//
//	/* Performing the Loop for Blinking LED */
//	for(int i=0;i<5;i++)
//	{
//		HAL_GPIO_WritePin(GPIOI,GPIO_PIN_6,GPIO_PIN_RESET);
//		HAL_Delay(1000);
//		HAL_GPIO_WritePin(GPIOI,GPIO_PIN_6,GPIO_PIN_SET);
//		HAL_Delay(1000);
//	}
//	/* Finally make the Pin 5 as High */
//	HAL_GPIO_WritePin(GPIOI,GPIO_PIN_5,GPIO_PIN_SET);
//	return LED_SUCCESS;
//}
//
//int ST_GPIO_Relay()
//{
//	GPIO_InitTypeDef GPIO_InitStruct = {0};
//	/* This Port is for Relay */
//	__HAL_RCC_GPIOE_CLK_ENABLE();
//	__HAL_RCC_GPIOB_CLK_ENABLE();
//
//	GPIO_InitStruct.Pin = GPIO_PIN_0;
//	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
//	GPIO_InitStruct.Pull = GPIO_NOPULL;
//	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
//	HAL_GPIO_Init(GPIOE,&GPIO_InitStruct);
//
//	/* Initially low the Pin */
//	HAL_GPIO_WritePin(GPIOE,GPIO_PIN_0,GPIO_PIN_RESET);
//
//	GPIO_InitStruct.Pin = GPIO_PIN_9;
//	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
//	GPIO_InitStruct.Pull = GPIO_NOPULL;
//	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
//	HAL_GPIO_InitStruct(GPIOB,&GPIO_InitStruct);
//
//	for(int i=0;i<2;i++)
//	{
//		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);
//		HAL_Delay(1000);
//		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_RESET);
//		HAL_Delay(1000);
//	}
//
//	/* High this Pin */
//	HAL_GPIO_WritePin(GPIOE,GPIO_PIN_0,GPIO_PIN_SET);
//	return RELAY_SUCCESS;
//}
//
//void ST_GPIO_Switch()
//{
//	GPIO_InitTypeDef GPIO_InitStruct = {0};
//	/* This Port is for Switch */
//	__HAL_RCC_GPIOK_CLK_ENABLE();
//
//	GPIO_InitStruct.Pin = GPIO_PIN_5;
//	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
//	GPIO_InitStruct.Pull = GPIO_NOPULL;
//	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
//	HAL_GPIO_Init(GPIOK,&GPIO_InitStruct);
//
//	/* Make this Port K - 5 as High so that it'll be connects to Self-Test */
//	HAL_GPIO_WritePin(GPIOK,GPIO_PIN_5,GPIO_PIN_SET);
//
//	GPIO_InitStruct.Pin = GPIO_PIN_4;
//	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;//doubt whether it's Floating mode or not.
//	GPIO_InitStruct.Pull = GPIO_NOPULL;
//	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
//	HAL_GPIO_Init(GPIOK,&GPIO_InitStruct);
//}
//void selfTestPost(void)
//{
//	if(ST_GPIO_LED() == LED_SUCCESS)
//		HAL_UART_Transmit(&huart1,(const uint8_t *)"LED_TESTING_SUCCESS",19,1000);
//	if(ST_GPIO_Relay() == RELAY_SUCCESS)
//		HAL_UART_Transmit(&huart1,(const uint8_t *)"RELAY_TESTING_SUCCESS",21,1000);
//
//}

/*This functions are only used for Initial Testing not for Final testing.*/
