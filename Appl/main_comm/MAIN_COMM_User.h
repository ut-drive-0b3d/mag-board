#ifndef MAIN_COMM_USER_H
#define MAIN_COMM_USER_H

#include "basetypes.h"

#define MAIN_COMM_HEADER_SIZE 4

void MAIN_COMM_User_Init(void);
void MAIN_COMM_User_Task1ms(void);
u8 MAIN_COMM_User_MessageReceived(u8 *frame);

#endif
