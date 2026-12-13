#include "MAIN_COMM_StatusLegacy.h"
#include "MAIN_COMM_StatusLegacy_Types.h"
#include "utils.h"
#include "posx.h"
#include "RFID_READER.h"


// *****************************************************************************


__IO t_MAIN_COMM_StatusLegacy MAIN_COMM_StatusLegacy;
__IO const u16 MAIN_COMM_StatusLegacy_Size = sizeof(t_MAIN_COMM_StatusLegacy);


// *****************************************************************************


void MAIN_COMM_StatusLegacy_Init(void)
{
	struct_to_zero((u8*)&MAIN_COMM_StatusLegacy, MAIN_COMM_StatusLegacy_Size);		
}

#define FLAG_RFID_DETECTED   6
#define FLAG_OUTRANGE        7

static void _StatusLegacy_SetFlag(u16 flag)
{
  MAIN_COMM_StatusLegacy.Flags |= 1 << flag;
}

static void _StatusLegacy_ClearFlag(u16 flag)
{
  MAIN_COMM_StatusLegacy.Flags &= ~(u16)(1 << flag);
}

void MAIN_COMM_StatusLegacy_Update(void)
{
  u16 i;
  u8 *p0 = (u8*)&POSXvar.Aree;
  u8 *p1 = (u8*)&MAIN_COMM_StatusLegacy.MagAree;
  for (i = 0; i < sizeof(t_MAIN_COMM_StatusLegacy_MagArea) * MAG_AREE_NUM_LEGACY; i++)
    p1[i] = p0[i];

  if (RFID_READER_IsTagValid()) 
    _StatusLegacy_SetFlag(FLAG_RFID_DETECTED);
  else
    _StatusLegacy_ClearFlag(FLAG_RFID_DETECTED);

  if (POSXvar.Status.Outrange) 
    _StatusLegacy_SetFlag(FLAG_OUTRANGE);
  else
    _StatusLegacy_ClearFlag(FLAG_OUTRANGE);
	
	RFID_READER_CopyTagTo((u8*)MAIN_COMM_StatusLegacy.TagCode); 
} 

u8* MAIN_COMM_StatusLegacy_GetP(void)
{
	return (u8*)&MAIN_COMM_StatusLegacy;
}

u16 MAIN_COMM_StatusLegacy_GetSize(void)
{
	return MAIN_COMM_StatusLegacy_Size;
}
