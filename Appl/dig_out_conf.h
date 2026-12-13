#ifndef __DIG_OUT_CONF_H
#define __DIG_OUT_CONF_H

#include "basetypes.h"

typedef enum 
{  
  DIG_OUT__CMD_LED_LED1,      	//PA1
  DIG_OUT__free1,             	//
  DIG_OUT__free2,             	//
  DIG_OUT__free3,             	//
  _DIG_OUT_COUNT_  
} t_DIG_OUT_Types;

typedef struct {
/* 00 */ u8 CMD_LED_LED1;  
/* 01 */ u8 free1;        
/* 02 */ u8 free2;        
/* 03 */ u8 free3;        
} t_DIG_OUT;

void DIG_OUT_CLK(void);

#endif
