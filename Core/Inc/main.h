/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32h7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Protocol.h"
#include <string.h>
#include <stdlib.h>
#include <dac81416.h>
#include <Loadcells.h>
#include <pressuresensor.h>
#include <DAQ_Selftest.h>
#include <dac_spi_comm.h>
#include <daqRs485.h>
/* USER CODE Variables Includes */
#define DEVELOPMENT_BOARD
#define LOADCELL 1
#define LOADCELL_INDICATOR 2
//#define HS 1

void Parse_Command(uint8_t Host_Command);
void ledToggling();
uint16_t read_daqRs485(uint8_t channel);
void handlingHostPackets(void);
void parseAndSetDac(uint8_t *cmdBuffer, uint8_t count);
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

#define HS 0
#undef HS
/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */
/* Extern Variables */
extern uint8_t tempHostCommand[];
extern HS_SSConfig lc[];
extern uint8_t clFlag;


#define SPI4_NSS_Pin GPIO_PIN_4
#define SPI4_NSS_GPIO_Port GPIOE
#define DAC_ALM_OUT_Pin GPIO_PIN_15
#define DAC_ALM_OUT_GPIO_Port GPIOF
#define DAC_CLR_Pin GPIO_PIN_0
#define DAC_CLR_GPIO_Port GPIOG
#define DAC_RESET_Pin GPIO_PIN_1
#define DAC_RESET_GPIO_Port GPIOG
#define SP4T_EN_Pin GPIO_PIN_6
#define SP4T_EN_GPIO_Port GPIOH
#define SP4T_A0_Pin GPIO_PIN_7
#define SP4T_A0_GPIO_Port GPIOH
#define SP4T_A1_Pin GPIO_PIN_8
#define SP4T_A1_GPIO_Port GPIOH
#define Boost_Enable_Pin GPIO_PIN_7
#define Boost_Enable_GPIO_Port GPIOC
#define Boost_mode_Pin GPIO_PIN_8
#define Boost_mode_GPIO_Port GPIOC
#define Boost_PG_Pin GPIO_PIN_9
#define Boost_PG_GPIO_Port GPIOC
#define SINGLEENDED_MUX_EN_Pin GPIO_PIN_14
#define SINGLEENDED_MUX_EN_GPIO_Port GPIOH
#define PS_AS3_Pin GPIO_PIN_15
#define PS_AS3_GPIO_Port GPIOH
#define PS_AS2_Pin GPIO_PIN_0
#define PS_AS2_GPIO_Port GPIOI
#define PS_AS1_Pin GPIO_PIN_1
#define PS_AS1_GPIO_Port GPIOI
#define PS_AS0_Pin GPIO_PIN_2
#define PS_AS0_GPIO_Port GPIOI
#define EF_Current_IC_Pin GPIO_PIN_7
#define EF_Current_IC_GPIO_Port GPIOD
#define Out_dis_Current_Pin GPIO_PIN_12
#define Out_dis_Current_GPIO_Port GPIOJ
#define Amp_PS_G1_Pin GPIO_PIN_12
#define Amp_PS_G1_GPIO_Port GPIOG
#define Amp_PS_G0_Pin GPIO_PIN_13
#define Amp_PS_G0_GPIO_Port GPIOG


/*Led Blinking Code*/
#define LED_Selftest_SPDT_Pin GPIO_PIN_5
#define LED_Selftest_SPDT_GPIO_Port GPIOI
#define LED_Pin GPIO_PIN_6
#define LED_GPIO_Port GPIOI
/* Relay Circuitry */
#define LED_Pin_TWO GPIO_PIN_9
#define LED_GPIO_TWO_Port GPIOB
#define relay_selftest_spdt_Pin GPIO_PIN_0
#define relay_selftest_spdt_GPIO_Port GPIOE

//rs485
#define RS485_SLR_Pin GPIO_PIN_8
#define RS485_SLR_GPIO_Port GPIOF
#define RS485_DE_Pin GPIO_PIN_9
#define RS485_DE_GPIO_Port GPIOF
#define RS485_DE_selftest_Pin GPIO_PIN_15
#define RS485_DE_selftest_GPIO_Port GPIOD
#define RS485_DPDT_SEL_Pin GPIO_PIN_15
#define RS485_DPDT_SEL_GPIO_Port GPIOJ
#define RS485_DPDT_OUT_D_Pin GPIO_PIN_9
#define RS485_DPDT_OUT_D_GPIO_Port GPIOG


/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
