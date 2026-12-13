#ifndef __DIG_IN_CONF_H
#define __DIG_IN_CONF_H

#include "basetypes.h"
#include "dig_in_types.h"

#define DEFAULT_DEBOUNCE_TIME 100 // in ms

typedef enum 
{
  DIG_IN__SWITCH1 = 0,    //PA5
  DIG_IN__SWITCH2,        //PA4
  DIG_IN__ADDR,           //PB10
  DIG_IN__TAG_IN_RANGE,   //PB15
  _DIG_IN_COUNT_
} t_DIG_IN_Types;

typedef struct {
  t_DIG_IN_Status SWITCH1;
  t_DIG_IN_Status SWITCH2;
  t_DIG_IN_Status ADDR;
  t_DIG_IN_Status TAG_IN_RANGE;
  t_DIG_IN_Status reserved; // Mantiene gli offset delle strutture di sistema in RAM.
} t_DIG_IN;

void DIG_IN_CLK(void);
	
#endif
