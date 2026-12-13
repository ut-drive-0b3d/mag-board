#include "buzzer.h"
#include "HW.h"
#include "EEvar.h"
#include "SYSTEM_DATA.h"
#include "system.h"

#define _ON     System_BUZZER_On()
#define _OFF    System_BUZZER_Off()

#define _MODE   SYSTEM_DATA.BuzzerMode
#define _TIME   SYSTEM_DATA.BuzzerTime

static u16 _s  = 0;

static u16 T1  = 0;
static u16 T0  = 0;
static u16 R   = 0;
static u16 D   = 0;

static u16 _t1 = 0;
static u16 _t0 = 0;
static u16 _r  = 0;
static u16 _d  = 0;

void BUZZER_Init(void)
{
  _OFF;
  _s = 0;  
}

void BUZZER_Task1ms(void)
{
  static u16 step = 0;
  if (++step >= 1000)
  {
    step = 0;
    // 1sec
    if (_TIME != BUZZER_TIME_INF) 
    {
      if (_TIME > 0)
      {
        _TIME--;
      }
      else
      {
        // scaduto il tempo fermo tutto
        BUZZER_SetMode(BZM__OFF, 0);
      }
    }
  }
  //
  switch (_s)
  {
    default:
    case 0:
      _OFF;
      break;
    
    case 0xff:
      _ON;
      break;
      
    case 1:
      _t1 = T1;      
      _t0 = T0;
      _r = R - 1;
      _d = D;
      //
      _s = 2;      
      break;
      
    case 2:
      _ON;
      if (_t1) _t1--;
      else
      {
        _t0 = T0;
        _s = 3;
      }
      break;
      
    case 3:
      _OFF;
      if (_t0) _t0--;
      else if (_r)
      {
        _r--;
        _t1 = T1;
        _s = 2;
      }
      else
      {       
        _d = D;
        _s = 4;
      }
      break; 
      
    case 4:
      _OFF;
      if (_d) _d--;
      else
      {
        _s = 1;
      }
      break;
  }
}

// time: durata in secondi
void BUZZER_SetMode(t_BuzzerMode mode, u16 time)
{
	if (time == 0) 
  {
    _TIME = 0;
    _MODE = BZM__OFF;
  }
  else
  {
    _TIME = (time != BUZZER_TIME_INF) ? time - 1 : BUZZER_TIME_INF;
    if (_MODE == mode) return; // se sta già suonando così allora esco (dopo aver aggiornato il tempo)
    _MODE = mode;
  }
  switch (_MODE)
  {
    default:
    case BZM__OFF: 
      _s = 0;
      return;
    
    case BZM__ON:
      _s = 0xff;
      return;
         
    case BZM__PULSED1:
      T1 = 250;
      T0 = 250;
      R  = 2;
      D  = 1000;
      break;
      
    case BZM__PULSED2:
      T1 = 1000;
      T0 = 200;
      R  = 5;
      D  = 5000;
      break;

    case BZM__FAST_BEEP:
      T1 = 200;
      T0 = 200;
      R  = 1;
      D  = 0;
      break;
      
    case BZM__SLOW_BEEP:
      T1 = 500;
      T0 = 500;
      R  = 1;
      D  = 0;
      break;
		
		case BZM__ERROR:
      T1 = 2500;
      T0 = 500;
      R  = 2;
      D  = 0;
      break;
  } 
  // comune a tutti quelli diversi da OFF, ON
  _s = 1;
}
