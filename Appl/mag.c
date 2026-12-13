#include "mag.h"
#include "system.h"
#include "HW.h"
#include "SYSTEM_DATA.h"
#include "EEvar.h"
//#include "posx.h"

// ************************************************************

__IO t_MAGvar MAGvar;

#define VDDA_VALUE            3300
#define CALIB_RUNNING_VALUE   149

const u16 MagZerosMuxNum = MAG_ZEROS_MUX_NUM;
const u16 MagZerosExtNum = MAG_ZEROS_EXT_NUM;
const u16 MagZerosTot = MAG_ZEROS_TOT;

// ************************************************************

#define _MUX_A__H()   HAL_GPIO_WritePin(GPIOB, GPIO_MUX_A_Pin, GPIO_PIN_SET)
#define _MUX_A__L()   HAL_GPIO_WritePin(GPIOB, GPIO_MUX_A_Pin, GPIO_PIN_RESET)
#define _MUX_B__H()   HAL_GPIO_WritePin(GPIOB, GPIO_MUX_B_Pin, GPIO_PIN_SET)
#define _MUX_B__L()   HAL_GPIO_WritePin(GPIOB, GPIO_MUX_B_Pin, GPIO_PIN_RESET)
#define _MUX_C__H()   HAL_GPIO_WritePin(GPIOB, GPIO_MUX_C_Pin, GPIO_PIN_SET)
#define _MUX_C__L()   HAL_GPIO_WritePin(GPIOB, GPIO_MUX_C_Pin, GPIO_PIN_RESET)

// ************************************************************

static void _config_mux_GPIO(void)
{
  /*GPIO_InitTypeDef s;
  
  //RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
  //RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
  
  s.GPIO_Pin    = MUX_A_pin | MUX_B_pin | MUX_C_pin;
  s.GPIO_Mode   = GPIO_Mode_OUT;
  s.GPIO_OType  = GPIO_OType_PP;
  s.GPIO_PuPd   = GPIO_PuPd_UP;
  s.GPIO_Speed  = GPIO_Speed_50MHz;
  GPIO_Init(GPIOB, &s);
  
  s.GPIO_Pin    = MUX_C_pin;
  s.GPIO_Mode   = GPIO_Mode_OUT;
  s.GPIO_OType  = GPIO_OType_PP;
  s.GPIO_PuPd   = GPIO_PuPd_UP;
  s.GPIO_Speed  = GPIO_Speed_50MHz;
  GPIO_Init(GPIOB, &s);*/
}

static void _set_mux(u8 i_mux)
{
  switch (i_mux)
  {
    case 0: _MUX_A__H(); _MUX_B__H(); _MUX_C__L(); break; // Y3   110
    case 1: _MUX_A__L(); _MUX_B__L(); _MUX_C__L(); break; // Y0   000
    case 2: _MUX_A__H(); _MUX_B__L(); _MUX_C__L(); break; // Y1   100
    case 3: _MUX_A__L(); _MUX_B__H(); _MUX_C__L(); break; // Y2   010
    case 4: _MUX_A__L(); _MUX_B__L(); _MUX_C__H(); break; // Y4   001
    case 5: _MUX_A__L(); _MUX_B__H(); _MUX_C__H(); break; // Y6   011
    case 6: _MUX_A__H(); _MUX_B__H(); _MUX_C__H(); break; // Y7	  111
    case 7: _MUX_A__H(); _MUX_B__L(); _MUX_C__H(); break; // Y5   101
  }                                                                          
}

// ************************************************************

static s32 _mag_d[MAG_ZEROS_TOT];
static s32 _mag_v[MAG_ZEROS_TOT];

#define NUM_OUTER_MAG 8

static u8 _i_mux = 0;

static u16 _calib_timer = 0;

static void _delta_update(void)
{
	u16 i;
	for (i = 0; i < MagZerosTot; i++)
	{
		MAGvar.Delta[i] = EEvar.MAGee.Calib.Max[i] - EEvar.MAGee.Calib.Min[i];		
	}
}

static void _ee_calib_reset(void)
{
	u16 i;
	for (i = 0; i < MagZerosTot; i++)
	{
		EEvar.MAGee.Calib.Value[i] = VDDA_VALUE / 2;
		EEvar.MAGee.Calib.Min[i] = 0xffff;
		EEvar.MAGee.Calib.Max[i] = 0;		
	}
}

static void _ee_user_reset(void)
{
	u16 i;
	for (i = 0; i < MagZerosTot; i++)
	{
		EEvar.MAGee.User.Offset[i] = 0;		
	}
}

void MAG_EE_Init(void)
{
	_ee_calib_reset();
	
	_ee_user_reset();
	
	EEvar.MAGee.User.kFilter.MuxCentral 				= 1;
	EEvar.MAGee.User.kFilter.MuxOuter 					= 1;
	EEvar.MAGee.User.kFilter.Ext 							= 1;
	
	EEvar.MAGee.User.CalibTime                 = 10; // = 1.0 secondi
	
	_delta_update();
}

void MAG_Init(void)
{ 
  u16 i;
	
	_config_mux_GPIO();

  _i_mux = 0;
  _set_mux(_i_mux);
	
	for (i = 0; i < MagZerosTot; i++)
	{		
		_mag_d[i] = 0;
		
		if (i < NUM_OUTER_MAG)
		{
			_mag_v[i] = VDDA_VALUE << EEvar.MAGee.User.kFilter.MuxOuter;
		}
		else if (i < MagZerosMuxNum - NUM_OUTER_MAG)
		{
			_mag_v[i] = VDDA_VALUE << EEvar.MAGee.User.kFilter.MuxCentral;
		}
		else if (i < MagZerosMuxNum)
		{
			_mag_v[i] = VDDA_VALUE << EEvar.MAGee.User.kFilter.MuxOuter;
		}
		else
		{
			_mag_v[i] = VDDA_VALUE << EEvar.MAGee.User.kFilter.Ext;
		}
		
		_mag_v[i] /= 2;
	}
	
	_delta_update();
	
	_calib_timer = 0;
  
	SYSTEM_DATA.CalibRunning = 0;
}

void MAG_Task1ms(void)
{
	if (_calib_timer) _calib_timer--;
}

void MAG_SetUpdateOffsetFlag(void)
{
  SYSTEM_DATA.UpdateOffsetFlag = ACTION_VALUE__GO; // 0xA5
}

static void _update_zero(u16 pos, u16 v, u8 k)
{
	_mag_d[pos] = v - (_mag_v[pos] >> k);
	_mag_v[pos] += _mag_d[pos];
	
	v = _mag_v[pos] >> k; // valore filtrato
	MAGvar.Zeros[pos] = v - EEvar.MAGee.Calib.Value[pos];
		
	// aggiungo la correzione dell'utente
	MAGvar.Zeros[pos] += EEvar.MAGee.User.Offset[pos];
	
	if (EEvar.MAGee.Calib.Min[pos] > v)
		MAGvar.Out[pos] = v - EEvar.MAGee.Calib.Min[pos]; // valore - (sono sotto al min)
	else if (EEvar.MAGee.Calib.Max[pos] < v)
		MAGvar.Out[pos] = v - EEvar.MAGee.Calib.Max[pos]; // valore + (sono sopra al max)
	else
		MAGvar.Out[pos] = 0; // 0: sono nel range compreso fra min e max
}

static void _update_calib(u16 pos, u16 v)
{
	EEvar.MAGee.Calib.Value[pos] = v;
			
	// trovo min e max dei sensori durante la calibrazione
	if (EEvar.MAGee.Calib.Min[pos] > v) EEvar.MAGee.Calib.Min[pos] = v;
	if (EEvar.MAGee.Calib.Max[pos] < v) EEvar.MAGee.Calib.Max[pos] = v;
}

// questa viene chiamata tutte le volte che ho completato 1 acquisizione sui 5 mux
// dopo 8 volte che chiamo questa funzione ho i valori aggiornati di tutti i sensori
// ritorna _i_mux -> per capire quando ho completato il giro di acquisizioni
u8 MAG_CalcZeros(void)
{
  u16 i, pos;
  
  if (SYSTEM_DATA.UpdateOffsetFlag == ACTION_VALUE__GO)
  {
    SYSTEM_DATA.UpdateOffsetFlag = ACTION_VALUE__NONE;
		
		_calib_timer = (u16)EEvar.MAGee.User.CalibTime * 100;
    
    SYSTEM_DATA.CalibRunning = CALIB_RUNNING_VALUE;
		
		_ee_calib_reset();
  }
  
  if (SYSTEM_DATA.CalibRunning == CALIB_RUNNING_VALUE)
  {		
    for (i = 0; i < MUX_NUM; i++)
    {
			pos = i * I_MUX_MAX + _i_mux;
			
      _update_calib(pos, HW__AN_IN__COM_MUX[i]);
    }
    for (i = 0; i < MagZerosExtNum; i++)
    {
			pos = MagZerosMuxNum + i;
			
			_update_calib(pos, HW__AN_IN__ADC_MAG[i]);			
    }
    if (!_calib_timer)
    {
			/* *********************** */
			/* calibrazione completata */
			/* *********************** */
			
      SYSTEM_DATA.CalibRunning = 0;
			
      System_SET___SaveEE_Flag();
			
			_delta_update();
    }		
  }
  else
  {
		for (i = 0; i < MUX_NUM; i++)
    {
      pos = i * I_MUX_MAX + _i_mux;
			
			if (pos < NUM_OUTER_MAG) 
			{
				_update_zero(pos, HW__AN_IN__COM_MUX[i], EEvar.MAGee.User.kFilter.MuxOuter);
			}
			else if (pos < MagZerosMuxNum - NUM_OUTER_MAG)
			{
				_update_zero(pos, HW__AN_IN__COM_MUX[i], EEvar.MAGee.User.kFilter.MuxCentral);
			}
			else
			{
				_update_zero(pos, HW__AN_IN__COM_MUX[i], EEvar.MAGee.User.kFilter.MuxOuter);
			}			
    }		
    for (i = 0; i < MagZerosExtNum; i++) 
    {
			pos = MagZerosMuxNum + i;
			
			_update_zero(pos, HW__AN_IN__ADC_MAG[i], EEvar.MAGee.User.kFilter.Ext);
    }
		
    POSX_Update();
  }
  
  if (++_i_mux >= I_MUX_MAX) _i_mux = 0;
  _set_mux(_i_mux);

	return _i_mux;
}

s16 MAG_GetZero(u16 i)
{
  if (i >= MagZerosTot) return 0;
  return MAGvar.Zeros[i];
}

#define _ZERO_EXT_MAX_VALUE   96
s8 MAG_GetZeroExt(u16 i)
{
  s16 v;
  if (i >= MagZerosExtNum) return 0;
  v = MAG_GetZero(MagZerosMuxNum + i);
  if (v < -_ZERO_EXT_MAX_VALUE) return -_ZERO_EXT_MAX_VALUE;
  if (v >  _ZERO_EXT_MAX_VALUE) return  _ZERO_EXT_MAX_VALUE;
  return (s8)v;
}
