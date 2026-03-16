 #ifndef INC_PROTOCOL_H_
#define INC_PROTOCOL_H_

/* User defined Macros */
/* ----- TX from Target ----- */
#define GET_CARD_STATUS_PACK			"545500"
#define GET_CARD_STATUS_NACK			"5455FF"
#define SET_HS_CFG_PACK					"545501"
#define SET_HS_CFG_NACK					"5455FF"
#define SET_SS_CFG_PACK					"545502"
#define SET_SS_CFG_NACK					"5455FF"
#define GET_HS_READINGS_PACK			"545503"
#define GET_HS_READINGS_NACK			"5455FF"
#define GET_LC_PACK						"545504"
#define GET_LC_NACK						"5455FF"
#define RESET_DAC_PACK					"545505"
#define NACK							"5455FF"
#define SET_INP_MODE_PACK           	"545508"
#define SET_MAIN_SCREEN_START_PACK       "545516"
/* --------------------------- */
/* ----- General Commands ----- */
#define CMD_SIZE			    6
#define DATA_SIZE				4
#define SIZE_OF_CHANNEL_NUM		2
#define TRUE					1
#define FALSE					0

/* --------------------------- */
/* ------ RX from Host -------- */
#define GET_CARD_STATUS 		0
#define SET_HS_CFG				1
#define SET_SS_CFG				2
#define GET_HS_READING			3
#define GET_LC					4
#define RESET_DAC				5
#define SET_LOAD				6
#define SET_ALL_LOAD			7
#define SET_INP_MODE            8
#define SET_CLOSEDLOOP          9
//#define CLOSE_LOOP			11
#define COMMON_SET				12
#define OPEN_LOOP 				13
#define CLOSE_LOOP				14
#define PHASE_EXIT				15
#define MAIN_SCREEN_START		16
#define HARD_EXCLUDED			17

/* ---------------------------  */
#define SIZE_OF_INT				4
#define SET_HS_PACK				"545501"
#define SET_SS_PACK				"545502"
#define SEND_HS_READING_CMND	"545503"
#define SEND_LC_CMND			"545504"
#define SEND_PS_CMND			"545505"
#define SET_LOAD_PACK			"545506"
#define SET_ALL_LOAD_PACK		"545507"
#define SET_CLOSEDLOOP_PACK		"545509"
#define COMMON_SET_PACK			"545512"
#define OPEN_LOOP_PACK			"545513"
#define CLOSE_LOOP_PACK			"545514"
#define MAIN_SCREEN_START_PACK  "545516"
#define HARD_EXCLUDED_PACK		"545517"
#define TRUE					1
#define FALSE					0

/*User Definition ends */

/* User Defined Structures */
typedef struct cfg
{
	uint8_t isHS;
	int16_t readLoadValue;
	uint16_t setLoadValue;
	uint16_t readPsValue;
	float multiFactor;
	short dacCode;
}HS_SSConfig;
#endif /* INC_PROTOCOL_H_ */
