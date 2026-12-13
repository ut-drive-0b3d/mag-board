#ifndef __HW_H
#define __HW_H

#include "system.h"
#include "dig_in.h"
#include "dig_out.h"
#include "analog_input.h"

typedef struct {
  t_DIG_OUT DIG_OUT;
  t_DIG_IN  DIG_IN;
  t_AN_IN   AN_IN;
} t_HW;

extern t_HW HW;

#define HW__AN_IN__COM_MUX   ((u16*)&HW.AN_IN.COM_MUX3)
#define HW__AN_IN__ADC_MAG   ((u16*)&HW.AN_IN.ADC_MAG1)

void HW_Init(void);

#endif
