#include "MAIN_COMM_Status.h"
#include "MAIN_COMM_Status_Types.h"
#include "utils.h"
#include "SYSTEM_DATA.h"
#include "Stats.h"
#include "posx.h"
#include "RFID_READER.h"
#include "mag.h"


// *****************************************************************************


__IO t_MAIN_COMM_Status MAIN_COMM_Status;
__IO const u16 MAIN_COMM_Status_Size = sizeof(t_MAIN_COMM_Status);


// *****************************************************************************


void MAIN_COMM_Status_Init(void)
{
	struct_to_zero((u8*)&MAIN_COMM_Status, MAIN_COMM_Status_Size);		
}

void MAIN_COMM_Status_Update(void)
{
	MAIN_COMM_Status.sys.vdda             = SYSTEM_DATA.VddaCalc;
	MAIN_COMM_Status.sys.cpu_temp         = SYSTEM_DATA.CpuTempX10;
	MAIN_COMM_Status.sys.conv_time        = Stats.AdcMuxFullConvTime;

	MAIN_COMM_Status.flags.posx_outrange  = POSX_IsOutrange();
	MAIN_COMM_Status.flags.posx_updated   = POSX_IsUpdated();
	MAIN_COMM_Status.flags.tag_valid      = RFID_READER_IsTagValid();
	MAIN_COMM_Status.flags.tag_in_range   = RFID_READER_IsTagInRange();
  
  MAIN_COMM_Status.flags.calib_running  = (SYSTEM_DATA.CalibRunning != 0);

	RFID_READER_CopyTagTo((u8*)MAIN_COMM_Status.tag.code);
							 
	MAIN_COMM_Status.aree[0].value 	= POSX_GetAreaValue(0);
	MAIN_COMM_Status.aree[1].value 	= POSX_GetAreaValue(1);

	MAIN_COMM_Status.aree[0].center = POSX_GetAreaCenter(0);
	MAIN_COMM_Status.aree[1].center = POSX_GetAreaCenter(1);

	MAIN_COMM_Status.zext.s1 = MAG_GetZeroExt(0);
	MAIN_COMM_Status.zext.s2 = MAG_GetZeroExt(1);
	MAIN_COMM_Status.zext.s3 = MAG_GetZeroExt(2);
	MAIN_COMM_Status.zext.s4 = MAG_GetZeroExt(3);
}

u8* MAIN_COMM_Status_GetP(void)
{
	return (u8*)&MAIN_COMM_Status;
}

u16 MAIN_COMM_Status_GetSize(void)
{
	return MAIN_COMM_Status_Size;
}
