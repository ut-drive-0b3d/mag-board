#include "MAIN_COMM_Info.h"
#include "MAIN_COMM_Info_Types.h"
#include "utils.h"
#include "SYSTEM_DATA.h"
#include "EEvar.h"


// *****************************************************************************


__IO t_MAIN_COMM_Info MAIN_COMM_Info;
__IO const u16 MAIN_COMM_Info_Size = sizeof(t_MAIN_COMM_Info);


// *****************************************************************************


void MAIN_COMM_Info_Init(void)
{
	struct_to_zero((u8*)&MAIN_COMM_Info, MAIN_COMM_Info_Size);		

	copy_struct((u8*)MAIN_COMM_Info.system_name, SYSTEM_NAME, SYSTEM_NAME_SIZE);
	copy_struct((u8*)MAIN_COMM_Info.serial_number, EEvar.SerialNumber, SERIAL_NUMBER_SIZE);
	copy_struct((u8*)MAIN_COMM_Info.sw_version, SW_VERSION, SW_VERSION_SIZE);

	MAIN_COMM_Info.uid[0] = SYSTEM_DATA.uid[0];
	MAIN_COMM_Info.uid[1] = SYSTEM_DATA.uid[1];
	MAIN_COMM_Info.uid[2] = SYSTEM_DATA.uid[2];
	
	MAIN_COMM_Info.flash_size = SYSTEM_DATA.FlashSize;
}

u8* MAIN_COMM_Info_GetP(void)
{
	return (u8*)&MAIN_COMM_Info;
}

u16 MAIN_COMM_Info_GetSize(void)
{
	return MAIN_COMM_Info_Size;
}
