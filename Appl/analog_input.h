#ifndef __ANALOG_INPUT_H
#define __ANALOG_INPUT_H

#include "system.h"

typedef struct {
  u16 COM_MUX3; 		//
  u16 COM_MUX2; 		//
  u16 COM_MUX1; 		//
  u16 COM_MUX5; 		//
  u16 COM_MUX4; 		//
	u16 _pad0;
  u16 ADC_MAG1; 		//
  u16 ADC_MAG2; 		//
  u16 ADC_MAG3; 		//
  u16 ADC_MAG4; 		//
  u16 TempSensRaw;
	u16 VrefIntRaw;		
	u16 Vbatt; 				// non usato
	u16 _pad2;
} t_AN_IN, *P_AN_IN;

void ANALOG_INPUT_Init(void);
void ANALOG_INPUT_Task1ms(void);
void ANALOG_INPUT_TaskMain(void);

#endif
