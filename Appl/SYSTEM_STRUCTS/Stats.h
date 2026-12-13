#ifndef __STATS_H
#define __STATS_H

#include "system.h"

typedef struct {
  u32 _dummy0; 
  u32 TaskFastCounter;
	u32 TaskMainCounter;
	u32 TaskMainExecEvery1ms;
  u32 SysTickReentering;
	u32 UpTime; // da quanto tempo e' accesa la board, in secondi
  u32 AdcMuxConvCounter;
	u32 AdcCpuConvCounter;
  u16 AdcMuxFullConvTime; // tempo di conversione di tutti i 40 sensori
  u16 AdcMuxSingleLineConvTime; // tempo di conversione dell'uscita dei mux
} t_Stats;

extern t_Stats Stats;

void Stats_Init(void);

#endif
