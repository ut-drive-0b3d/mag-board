#include "analog_input.h"
#include "analog_input_driver.h"
#include "utils.h"
#include "HW.h"
#include "SYSTEM_DATA.h"
#include "EEvar.h"
#include "Stats.h"

// ************************************************************

#define TEMP_SENS_V25        (s32)760 // mV
#define TEMP_SENS_AVG_SLOPE  (s32)25  // mV/degC x 10

static s32 _ComputeTemperature(u32 v_sense)
{
  s32 t;                        // esempio:
	t = (s32)v_sense;					    // 781 = (970 * 3300) / 0xfff
  t = t - TEMP_SENS_V25; 				// 781 - 760 = 21
	t = t * 100;									// 21 * 100 = 2100
	t = t / TEMP_SENS_AVG_SLOPE;	// 2100 / 25 = 84
  t = t + 250;									// 84 + 250 = 334 -> 33.4degC
  return t;
}

static s32 _ComputeVDDA(__IO u32 measure)
{	
	s32 v;
	v = (s32)3300 * (s32)SYSTEM_DATA.VrefIntCal;
	v = v / measure;
	return v;
}

// ***

static u16 _vdda_value;

static void _update_vdda_value(void)
{
	if (EEvar.SYSee.AI_FIXED_VDDA)
		_vdda_value = (u32)SYSTEM_DATA.AdcFixedVddaValue;
	else
		_vdda_value = (u32)SYSTEM_DATA.VddaCalc;
}

// *** INIT ***************************************************

#define SENS_NUM   2
static s32 _sens_d[SENS_NUM];
static s32 _sens_v[SENS_NUM];

static u16 _mux_full_conv_timer = 0;
static u16 _mux_single_line_conv_timer = 0;

__IO u8 AI_kFilter_Sens;

void ANALOG_INPUT_Init(void)
{
	u16 i;
	
	for (i = 0; i < SENS_NUM; i++)
	{
		_sens_d[i] = 0;
		_sens_v[i] = 0;
	}
	
	_mux_full_conv_timer = 0;
	_mux_single_line_conv_timer = 0;

	AI_kFilter_Sens = 3;
		
	_update_vdda_value();
	   
  ANALOG_INPUT_DRIVER_Init();
}

static u16 _raw_to_mv(u32 raw)
{
  u32 n;
  n = raw * (u32)_vdda_value;	
  n /= 0x0FFF;
	return (u16)n; // risultato in mV
}

static u16 _get_avg_N_delete_X(u16 *v, u8 N, u8 X)
{
  u8 i;
  u32 avg = 0;
  for (i = X/2; i < N-X/2; i++)
  {
    avg += v[i];
  }
  avg /= N - X;
  return avg;
}


// ************************************************************

#define MIN_SAMPLE_NUM       4
#define MAX_SAMPLE_NUM			60 // definisco il numero max di sample che posso prendere per un singolo canale ad

// ***

#define MAG_NUM   4

static u16 _sample_mag[ADC_CPU_NUM * MAX_SAMPLE_NUM];
static u16 _sample_mag_i = 0;

// ***

static u16 _sample_mux[ADC_MUX_NUM * MAX_SAMPLE_NUM];
static u16 _sample_mux_i = 0;

static u8 _skip_sample = 0;

// ************************************************************

static void _fix_adc_params(void)
{
	if (EEvar.SYSee.AI_SAMPLE_NUM < MIN_SAMPLE_NUM)
	{
		SYSTEM_DATA.AdcMagSampleNum = MIN_SAMPLE_NUM;
	}
	else if (EEvar.SYSee.AI_SAMPLE_NUM > MAX_SAMPLE_NUM)
	{
		SYSTEM_DATA.AdcMagSampleNum = MAX_SAMPLE_NUM;
	}
	else
	{
		SYSTEM_DATA.AdcMagSampleNum = EEvar.SYSee.AI_SAMPLE_NUM;
	}
	
	if (EEvar.SYSee.AI_SAMPLE_NUM > MIN_SAMPLE_NUM)
	{
		if (EEvar.SYSee.AI_SAMPLE_DELETE > EEvar.SYSee.AI_SAMPLE_NUM - MIN_SAMPLE_NUM)
			SYSTEM_DATA.AdcMagSampleDelete = EEvar.SYSee.AI_SAMPLE_NUM - MIN_SAMPLE_NUM;
		else
			SYSTEM_DATA.AdcMagSampleDelete = EEvar.SYSee.AI_SAMPLE_DELETE;
	}
	else
	{
		SYSTEM_DATA.AdcMagSampleDelete = 0;
	}
		
	SYSTEM_DATA.AdcMagSampleDelete /= 2;
	SYSTEM_DATA.AdcMagSampleDelete *= 2; // faccio in modo che sia sempre un numero pari
}

// ************************************************************

static void _conv(void)
{
	static u16 i, raw, raw2[ADC_CPU_NUM];

	/* ******* */
	/* ADC CPU */
	/* ******* */
	
	if (ANALOG_INPUT_DRIVER__ADC_CPU__IsEOC())
	{
		for (i = 0; i < ADC_CPU_NUM; i++)
		{
			_sample_mag[_sample_mag_i + i * MAX_SAMPLE_NUM] = ADC_CPU_ConvertedValue[i];      
		}		
		if (++_sample_mag_i >= SYSTEM_DATA.AdcMagSampleNum)
		{
			for (i = 0; i < ADC_CPU_NUM; i++)
			{
				array_u16_sort(&_sample_mag[i * MAX_SAMPLE_NUM], SYSTEM_DATA.AdcMagSampleNum);
				raw2[i] = _get_avg_N_delete_X(&_sample_mag[i * MAX_SAMPLE_NUM], SYSTEM_DATA.AdcMagSampleNum, SYSTEM_DATA.AdcMagSampleDelete);
			}
			
			for (i = 0; i < MAG_NUM; i++)
			{
				HW__AN_IN__ADC_MAG[i] = _raw_to_mv(raw2[i]);
			}
			
			// solo raw per questi 2
			HW.AN_IN.TempSensRaw	= raw2[ADC_CPU_POS__TEMPSENS];
			HW.AN_IN.VrefIntRaw  	= raw2[ADC_CPU_POS__VREFINT];
		
			// calcolo temperatura e vdda						
			{
				u16 v[2];
				
				v[0] = _ComputeTemperature(_raw_to_mv(HW.AN_IN.TempSensRaw));
				v[1] = _ComputeVDDA(HW.AN_IN.VrefIntRaw);
				
				for (i = 0; i < SENS_NUM; i++)
				{
					_sens_d[i] = v[i] - (_sens_v[i] >> AI_kFilter_Sens);
					_sens_v[i] += _sens_d[i];					
				}
			
				SYSTEM_DATA.CpuTempX10 	= _sens_v[0] >> AI_kFilter_Sens;
				SYSTEM_DATA.VddaCalc			= _sens_v[1] >> AI_kFilter_Sens;
				
				_update_vdda_value();
			}
			
			_sample_mag_i = 0;
		}
						
		ANALOG_INPUT_DRIVER__ADC_CPU__StartConv();
	}
	
	
	
	/* ******* */
	/* ADC MUX */
	/* ******* */
	
  if (ANALOG_INPUT_DRIVER__ADC_MUX__IsEOC())
  {    
		if (_skip_sample)
		{
			// dopo il cambio di mux aspetto un po' prima di prendere nuovi valori
			_skip_sample--;
		}
		else
		{			
			for (i = 0; i < ADC_MUX_NUM; i++)
			{
				_sample_mux[_sample_mux_i + i * MAX_SAMPLE_NUM] = ADC_MUX_ConvertedValue[i];      
			}
			if (++_sample_mux_i >= SYSTEM_DATA.AdcMagSampleNum)
			{
				for (i = 0; i < ADC_MUX_NUM; i++)
				{
					array_u16_sort(&_sample_mux[i * MAX_SAMPLE_NUM], SYSTEM_DATA.AdcMagSampleNum);
					raw = _get_avg_N_delete_X(&_sample_mux[i * MAX_SAMPLE_NUM], SYSTEM_DATA.AdcMagSampleNum, SYSTEM_DATA.AdcMagSampleDelete);
					HW__AN_IN__COM_MUX[i] = _raw_to_mv(raw);
				}
				_sample_mux_i = 0;
				
				// calcolo pos e aggiorno i tempi
				
				if (MAG_CalcZeros() == 0)
				{
					Stats.AdcMuxFullConvTime = _mux_full_conv_timer;
					_mux_full_conv_timer = 0;
				}

				Stats.AdcMuxSingleLineConvTime = _mux_single_line_conv_timer;
				_mux_single_line_conv_timer = 0;
				
				// ***
				
				_skip_sample = EEvar.SYSee.AI_SAMPLE_TO_SKIP;
			}
		}
				
    ANALOG_INPUT_DRIVER__ADC_MUX__StartConv();
  }
}

void ANALOG_INPUT_Task1ms(void)
{  
  _mux_full_conv_timer++;
	_mux_single_line_conv_timer++;
}
  
void ANALOG_INPUT_TaskMain(void)
{   
	_fix_adc_params();
  _conv();  
}
