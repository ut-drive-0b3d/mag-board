#ifndef __LEDS_H
#define __LEDS_H	

#include "system.h"

typedef enum {
    LDC__LED1 = 0,
    /*LDC__LED2,
    LDC__STAT,
    LDC__DATA,*/
    LDC__COUNT__
} t_LedColor;

typedef enum {
  LDM__OFF = 0,
  LDM__ON,
  LDM__SLOW_BLINK,  // [ on(1.00s), off(1.00s) ] x 1 + delay 0.0s
  LDM__3_FAST,      // [ on(0.40s), off(0.40s) ] x 3 + delay 1.5s
  LDM__FAST_BLINK,  // [ on(0.20s), off(0.20s) ] x 1 + delay 0.0s
  LDM__COUNT__
} t_LedMode;

// ***

void LEDS_WriteHandled(t_LedColor i, u8 value);

void LEDS_Init(void);
void LEDS_Task1ms(void);

void LEDS_SetMode(t_LedColor i, t_LedMode mode);
#define LEDS_SetMode_NOCHANGES(i)

#endif
