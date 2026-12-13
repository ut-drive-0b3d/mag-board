#ifndef __SYSTEM_H
#define __SYSTEM_H	

#include "basetypes.h"

// ****************************************************************************

												     //01234567890 -> 11 byte + 1 byte (terminatore)
 												     //xxx10203040 -> xxx = famiglia prodotto
												     //               versione: 10.20.30.40
#define SW_VERSION_STR		    "MAG02000101" 

// ****************************************************************************

#define SERIAL_NUMBER_SIZE    8

// ****************************************************************************

#define SYSTEM_NAME_SIZE 8
extern const u8 SYSTEM_NAME[SYSTEM_NAME_SIZE];

#define SW_VERSION_SIZE 12
extern const u8 SW_VERSION[SW_VERSION_SIZE];

// ****************************************************************************

void System_Init(void);
void System_TaskMain(void);
void System_Reset(void);

// ****************************************************************************

u8    System_GET___ResetCpu_Flag(void);
void  System_SET___ResetCpu_Flag(void);
void  System_CLEAR_ResetCpu_Flag(void);

u8    System_GET___SaveEE_Flag(void);  
void  System_SET___SaveEE_Flag(void);  
void  System_CLEAR_SaveEE_Flag(void);

void System_BUZZER_On(void);
void System_BUZZER_Off(void);
  
#endif
