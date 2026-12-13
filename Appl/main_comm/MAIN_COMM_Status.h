#ifndef __MAIN_COMM_STATUS_H
#define __MAIN_COMM_STATUS_H

#include "basetypes.h"

// ***

void MAIN_COMM_Status_Init(void);
void MAIN_COMM_Status_Update(void);
u8*  MAIN_COMM_Status_GetP(void);
u16  MAIN_COMM_Status_GetSize(void);

#endif
