#include "dig_out.h"
#include "dig_out_types.h"
#include "dig_out_conf.h"
#include "dig_out_if.h"

extern const t_DIG_OUT_GPIO DIG_OUT_GPIO[_DIG_OUT_COUNT_];

static u8 _prev_cmd[_DIG_OUT_COUNT_];

// ***

void DIG_OUT_On(t_DIG_OUT_Types i)
{
  _CMD[i] = 1;
  _prev_cmd[i] = _CMD[i];
  
  if (DIG_OUT_GPIO[i].enable)
		HAL_GPIO_WritePin(DIG_OUT_GPIO[i].port, DIG_OUT_GPIO[i].pin, GPIO_PIN_SET);  
}

void DIG_OUT_Off(t_DIG_OUT_Types i)
{
  _CMD[i] = 0;
  _prev_cmd[i] = _CMD[i];
  
  if (DIG_OUT_GPIO[i].enable)
    HAL_GPIO_WritePin(DIG_OUT_GPIO[i].port, DIG_OUT_GPIO[i].pin, GPIO_PIN_RESET);
}

void DIG_OUT_Toggle(t_DIG_OUT_Types i)
{
  _CMD[i] = (_CMD[i]) ? 0 : 1;
  _prev_cmd[i] = _CMD[i];
  
  if (DIG_OUT_GPIO[i].enable)
    DIG_OUT_GPIO[i].port->ODR ^= DIG_OUT_GPIO[i].pin;
}

u8 DIG_OUT_Read(t_DIG_OUT_Types i)
{
  if (!DIG_OUT_GPIO[i].enable) 
		return 0;
  return (HAL_GPIO_ReadPin(DIG_OUT_GPIO[i].port, DIG_OUT_GPIO[i].pin) == GPIO_PIN_SET);
}

// ***

void DIG_OUT_Init(void)
{
  GPIO_InitTypeDef s;  
	u8 i;
  
	DIG_OUT_CLK();
	
	s.Mode 	= GPIO_MODE_OUTPUT_PP;
  s.Pull 	= GPIO_NOPULL;
  s.Speed = GPIO_SPEED_FREQ_LOW;
  
  // configuro i pin
	for (i = 0; i < _DIG_OUT_COUNT_; i++)
  {
    if (DIG_OUT_GPIO[i].enable)
    {
      // Configure the GPIO pin
      s.Pin = DIG_OUT_GPIO[i].pin;
      HAL_GPIO_Init(DIG_OUT_GPIO[i].port, &s);
    }
  }  
  
  // setto il valore di default
	for (i = 0; i < _DIG_OUT_COUNT_; i++)
  {
    if (DIG_OUT_GPIO[i].default_value)
      DIG_OUT_On((t_DIG_OUT_Types)i);
    else
      DIG_OUT_Off((t_DIG_OUT_Types)i);
  }
}

// ***

void DIG_OUT_TaskMain(void)
{  
}

void DIG_OUT_Task1ms(void)
{
	u8 i;	
	for (i = 0; i < _DIG_OUT_COUNT_; i++)
  {
    if (_CMD[i] != 0) 
    {
      // importante: forzo questo valore
      // se dall'esterno mi settano 2 -> sarà sempre diverso da _prev_cmd
      _CMD[i] = 1;
    }
    if (_prev_cmd[i] != _CMD[i])
    {
      if (_CMD[i]) 
        DIG_OUT_On((t_DIG_OUT_Types)i);
      else
        DIG_OUT_Off((t_DIG_OUT_Types)i);
    }
  }
}
