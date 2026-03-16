#ifndef INC_PRESSURESENSOR_H_
#define INC_PRESSURESENSOR_H_


#define PS0_SELECT 0X03
#define PS1_SELECT 0X04
#define PS2_SELECT 0X05
#define PS3_SELECT 0X06
#define PS4_SELECT 0X07
#define PS5_SELECT 0X08
#define PS6_SELECT 0X09
#define PS7_SELECT 0X10
#define PS8_SELECT 0X11
#define PS9_SELECT 0X12
#define PS10_SELECT 0X13
#define PS11_SELECT 0X14
#define PS12_SELECT 0X15
#define PS13_SELECT 0X16
#define PS14_SELECT 0X17
#define PS15_SELECT 0X18
#define PS16_SELECT 0X19
#define PS17_SELECT 0X20
#define PS18_SELECT 0X21
#define PS19_SELECT 0X22
#define PS20_SELECT 0X23
#define PS21_SELECT 0X24

#define SAMPLE_COUNT 1
// function prototypes
void configure_PGA();
uint16_t getPressureSensorReading(int chNum);
extern ADC_HandleTypeDef hadc3;
#endif /* INC_PRESSURESENSOR_H_ */
