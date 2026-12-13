#ifndef __ANALOG_INPUT_DRIVER_H
#define __ANALOG_INPUT_DRIVER_H

#include "system.h"

#define ADC_MUX_NUM   5 
#define ADC_CPU_NUM		6

#define ADC_CPU_POS__TEMPSENS   4
#define ADC_CPU_POS__VREFINT    5

extern __IO u16 ADC_MUX_ConvertedValue[ADC_MUX_NUM];
extern __IO u16 ADC_CPU_ConvertedValue[ADC_CPU_NUM];

void ANALOG_INPUT_DRIVER_Init(void);

u8   ANALOG_INPUT_DRIVER__ADC_MUX__IsEOC(void);
void ANALOG_INPUT_DRIVER__ADC_MUX__StartConv(void);

u8   ANALOG_INPUT_DRIVER__ADC_CPU__IsEOC(void);
void ANALOG_INPUT_DRIVER__ADC_CPU__StartConv(void);

#endif
