#ifndef __MAIN_COMM_H
#define __MAIN_COMM_H

#include "basetypes.h"

void MAIN_COMM_Init(void);
void MAIN_COMM_Task1ms(void);
void MAIN_COMM_TaskMain(void);

void MAIN_COMM_RxCompleted_IT(void);
void MAIN_COMM_TxCompleted_IT(void);
void MAIN_COMM_Error_IT(void);
void MAIN_COMM_Abort_IT(void);

#endif
