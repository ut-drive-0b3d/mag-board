#ifndef __EEVAR_H
#define __EEVAR_H

// ***

#include "system.h"
#include "SYSTEM_DATA.h"
#include "mag.h"
#include "posx.h"

// ***

typedef struct {
	u16 s_rev; // struct rev	
	u16 s_len; // struct len
	u16 s_crc; // struct crc16
	u16 c_crc; // crc16 di questa struttura
} t_CTRL_EE, *P_CTRL_EE;

// ***

typedef struct {	
  u8      	_dummy_begin[8];	                  //   0 lascio liberi questi byte, all'inizio su queste pos ho avuto problemi
  u8        SerialNumber[SERIAL_NUMBER_SIZE];   //   8
  t_SYS_EE  SYSee;						                  //  16 (+ 16)
	t_CTRL_EE SYSctrl;        	                  //  32 (+  8)
  t_MAG_EE	MAGee;						                  //  40 (+356)
	t_CTRL_EE MAGctrl;					                  // 396 (+  8)
	t_POSX_EE POSXee;         	                  // 404 (+ 16) 
	t_CTRL_EE POSXctrl;       	                  // 420 (+  8)
	u8        _dummy_end[84];                     // 428 (+ 84)
} t_EEvar;                  	                  // *** size: 512 byte ***

// ***

#define EE_VAR_NUM              sizeof(t_EEvar)
#define EE_VIRTUAL_ADDR_NUM     sizeof(t_EEvar) / 2

// ***

extern t_EEvar EEvar;
extern u16 EE_VirtualAddr[EE_VIRTUAL_ADDR_NUM];

// ***

void EEvar_Init(void);
void EEvar_Save(void);

#endif
