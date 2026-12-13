#ifndef __BUZZER_H
#define __BUZZER_H	

#include "system.h"

// le prime 4 voci devono restare così in quanto comuni a station !!!
typedef enum {
  BZM__OFF = 0,
  BZM__ON,
  BZM__PULSED1, // [ on(0.5s), off(0.5s) ] x 2 + delay 1.0s
  BZM__PULSED2, // [ on(1.0s), off(0.2s) ] x 5 + delay 5.0s
  BZM__FAST_BEEP,
  BZM__SLOW_BEEP,
  BZM__ERROR,		// [ on(2.5s), off(0.5s) ] x 5 + delay 2.5s
  BZM__COUNT__
} t_BuzzerMode;

void BUZZER_Init(void);
void BUZZER_Task1ms(void);

// da usare con SetMode: non smette mai di suonare
#define BUZZER_TIME_INF 0xffff

// time: durata in secondi
void BUZZER_SetMode(t_BuzzerMode mode, u16 time);

#define BUZZER_SetMode_ON()     BUZZER_SetMode(BZM__ON, BUZZER_TIME_INF)
#define BUZZER_SetMode_OFF()    BUZZER_SetMode(BZM__OFF, 0)
#define BUZZER_SetMode_ERROR()  BUZZER_SetMode(BZM__ERROR, 10)

#endif
