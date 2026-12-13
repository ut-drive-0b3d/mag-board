#include "system.h"
#include "SYSTEM_DATA.h"
#include "stm32f4xx.h"
#include "tim.h"
#include "EEvar.h"

																				//0123456 -> 7 byte + 1 byte (terminatore)
const u8 SYSTEM_NAME[SYSTEM_NAME_SIZE] = "M2S40E4";
const u8 SW_VERSION[SW_VERSION_SIZE] __attribute__((section(".sw_version"))) = SW_VERSION_STR;



#define RESET_CPU_SET_VALUE     0x4B

u8    System_GET___ResetCpu_Flag(void) { return (u8)(SYSTEM_DATA.ResetCpu_Flag == RESET_CPU_SET_VALUE); }
void  System_SET___ResetCpu_Flag(void) { SYSTEM_DATA.ResetCpu_Flag = RESET_CPU_SET_VALUE; }
void  System_CLEAR_ResetCpu_Flag(void) { SYSTEM_DATA.ResetCpu_Flag = 0; }

u8    System_GET___SaveEE_Flag(void) { return (u8)(SYSTEM_DATA.SaveEE_Flag == SAVE_EE__GO); } // 0x8E = 142
void  System_SET___SaveEE_Flag(void) { SYSTEM_DATA.SaveEE_Flag = SAVE_EE__GO; }
void  System_CLEAR_SaveEE_Flag(void) { SYSTEM_DATA.SaveEE_Flag = SAVE_EE__NONE; }

// ********************************************************************************************

void System_Init(void)
{  
  System_CLEAR_ResetCpu_Flag();
  System_CLEAR_SaveEE_Flag();
  
  HAL_TIM_Base_Start(&htim1); /* timer del buzzer */
}

void System_BUZZER_On(void)
{
	if (EEvar.SYSee.BUZZER_EN)
		HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
	else
		HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
}
void System_BUZZER_Off(void)
{
	HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
}

void System_Reset(void)
{
	// disable irqs... is it really necessary?
	__disable_irq();
	// restart system
	NVIC_SystemReset();
	// should be never in here
	while (1);
}

// ********************************************************************************************

void System_TaskMain(void)
{	

}
