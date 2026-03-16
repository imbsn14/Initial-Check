#ifndef INC_LOADCELLS_H_
#define INC_LOADCELLS_H_


#define HS_PRESENT 1
#define HS0_SELECT 0X00
#define HS1_SELECT 0X01
#define HS2_SELECT 0X02

#define LS0_SELECT 0X03
#define LS1_SELECT 0X04
#define LS2_SELECT 0X05
#define LS3_SELECT 0X06
#define LS4_SELECT 0X07
#define LS5_SELECT 0X08
#define LS6_SELECT 0X09
#define LS7_SELECT 0X10
#define LS8_SELECT 0X11
#define LS9_SELECT 0X12
#define LS10_SELECT 0X13
#define LS11_SELECT 0X14
#define LS12_SELECT 0X15
#define LS13_SELECT 0X16
#define LS14_SELECT 0X17
#define LS15_SELECT 0X18
#define LS16_SELECT 0X19
#define LS17_SELECT 0X20
#define LS18_SELECT 0X21
#define LS19_SELECT 0X22
#define LS20_SELECT 0X23
#define LS21_SELECT 0X24

// Define the hexadecimal values for each channel for PGA1
#define AMP_D_G0  0x01
#define AMP_D_G1  0x02
#define AMP_D_G2  0x04
#define AMP_D_G3  0x08
#define AMP_D_G4  0x10

// Define the hexadecimal values for each channel for PGA2
#define AMP_D2_G0 0x01
#define AMP_D2_G1 0x02


void configure_PGA1();
void configure_PGA2();
uint16_t getLoadCellReading(int chNum);

#endif
