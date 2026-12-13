#ifndef __RFID_READER_H
#define __RFID_READER_H

#include "basetypes.h"

#define RFID_READER_TAG_SIZE   5
typedef struct {
  u8  Tag[RFID_READER_TAG_SIZE];
  u8  TagValid:1;
  u8  TagInRange:1;
	u8  _dummy:6;
} t_RFID_READER_Status;

extern t_RFID_READER_Status RFID_READER_Status;

u8 Process_ID12_Message(u8 *b, t_RFID_READER_Status *p_status);

// ***

void RFID_READER_CopyTagTo(u8 *tag);
u8   RFID_READER_IsTagValid(void);
u8   RFID_READER_IsTagInRange(void);

void RFID_READER_Init(void);  
void RFID_READER_Task1ms(void);
void RFID_READER_TxCompleted_IT(void);
void RFID_READER_RxCompleted_IT(void);
void RFID_READER_Error_IT(void);
void RFID_READER_Abort_IT(void);

#endif
