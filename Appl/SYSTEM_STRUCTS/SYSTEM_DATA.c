#include "SYSTEM_DATA.h"
#include "utils.h"
#include "EEvar.h"

// ************************************************************
// ************************************************************
// ************************************************************


#define UID_WORDS        ((const volatile uint32_t *)UID_BASE)
#define FLASH_SIZE_ADDR  ((const volatile u16 *)FLASHSIZE_BASE)
#define VREFINT_CAL_ADDR ((const volatile u16 *)0x1FFF7A2A) // Calibrato a 30 C con VDDA a 3.3 V

void SYSTEM_DATA_Init(void)
{
	struct_to_zero((u8*)&SYSTEM_DATA, sizeof(SYSTEM_DATA));
  
  // ***

  SYSTEM_DATA.uid[0] = UID_WORDS[0];
	SYSTEM_DATA.uid[1] = UID_WORDS[1];
	SYSTEM_DATA.uid[2] = UID_WORDS[2];

  SYSTEM_DATA.FlashSize = *FLASH_SIZE_ADDR;
  SYSTEM_DATA.VrefIntCal = *VREFINT_CAL_ADDR;

  SYSTEM_DATA.SaveEE_Flag = SAVE_EE__NONE;
  SYSTEM_DATA.UpdateOffsetFlag = ACTION_VALUE__NONE;
	
	SYSTEM_DATA.AdcFixedVddaValue = 3300;
}
 

void SYS_EE_Init(void)
{
	EEvar.SYSee.BUZZER_EN 								= 1;
	
	EEvar.SYSee.AI_FIXED_VDDA 						= 0;
	
	EEvar.SYSee.AI_SAMPLE_TO_SKIP 				= 80;
  EEvar.SYSee.AI_SAMPLE_NUM 						= 40;
  EEvar.SYSee.AI_SAMPLE_DELETE 					= 20;
}
