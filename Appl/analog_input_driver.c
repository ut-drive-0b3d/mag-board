#include "analog_input_driver.h"
#include "system.h"
#include "Stats.h"
#include "adc.h"

// ************************************************************

__IO u16 ADC_MUX_ConvertedValue[ADC_MUX_NUM];
__IO u16 ADC_CPU_ConvertedValue[ADC_CPU_NUM];

__IO u8 _adc_mux__is_eoc = 0;
__IO u8 _adc_cpu__is_eoc = 0;

// ************************************************************

void ANALOG_INPUT_DRIVER_Init(void)
{  
  u16 i;
	
  for (i = 0; i < ADC_MUX_NUM; i++)
    ADC_MUX_ConvertedValue[i] = 0;
	
	for (i = 0; i < ADC_CPU_NUM; i++)
    ADC_CPU_ConvertedValue[i] = 0;
  
  ANALOG_INPUT_DRIVER__ADC_MUX__StartConv();
  ANALOG_INPUT_DRIVER__ADC_CPU__StartConv();
}

// ************************************************************

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
  if (hadc->Instance == ADC1) /* CPU */
  {
    _adc_cpu__is_eoc = 1;
    HAL_ADC_Stop_DMA(&hadc1);
  }
  else if (hadc->Instance == ADC2) /* MUX */
  {
    _adc_mux__is_eoc = 1;
    HAL_ADC_Stop_DMA(&hadc2);
  }
}

u8 ANALOG_INPUT_DRIVER__ADC_MUX__IsEOC(void)
{
  return _adc_mux__is_eoc;
}

void ANALOG_INPUT_DRIVER__ADC_MUX__StartConv(void)
{
	Stats.AdcMuxConvCounter++;
	
  _adc_mux__is_eoc = 0;
  HAL_ADC_Start_DMA(&hadc2, (uint32_t*)ADC_MUX_ConvertedValue, ADC_MUX_NUM);  
}

// ************************************************************

u8 ANALOG_INPUT_DRIVER__ADC_CPU__IsEOC(void)
{
  return _adc_cpu__is_eoc;
}

void ANALOG_INPUT_DRIVER__ADC_CPU__StartConv(void)
{
	Stats.AdcCpuConvCounter++;

  _adc_cpu__is_eoc = 0;  
  HAL_ADC_Start_DMA(&hadc1, (uint32_t*)ADC_CPU_ConvertedValue, ADC_CPU_NUM);  
}
