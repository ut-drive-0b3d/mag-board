#ifndef __POSX_H
#define __POSX_H

#include "basetypes.h"

typedef struct {
  s32 value;  // peso di questa zona, se 0 allora NON DEFINITA
  s16 center; // centro pesato in maniera opportuna
  s8  i0;     // indice inizio
  s8  i1;     // indice fine  
} t_PosxArea; // *** size: 8 byte ***

#define POSX_UPDATE_TIMEOUT     250
typedef struct {
  u16 OutrangeTime;
  u16 UpdateTimer;
  u8  Outrange:1;  
  u8  Updated:1;  
  u8  _pad0:6;
  u8  _pad1[3];
  s16 ZeroMean;
  s16 ZeroTh;
  s16 ZeroMin;
  s16 ZeroMax;
} t_PosxStatus;

#define POSX_AREE_NUM   2
typedef struct {  
  t_PosxArea      Aree[POSX_AREE_NUM]; // 2 elementi perche' mi interessano solo le 2 aree piu' grandi 
  t_PosxStatus    Status;  
} t_POSXvar;

// ************************************************************

typedef struct {
	u8 Skip1St; // numero di sensori da saltare all'inizio del vettore di zeri 
	u8 SkipEnd; // come sopra ma alla fine	
} t_POSX_EE_Skip;

#define POSX_EE_REV   0x0100
typedef struct {
	t_POSX_EE_Skip 	CalcMeanZeros;		//  0
	t_POSX_EE_Skip 	CalcAreaZeros;		//  2
	s8  						ZeroThOffset;			//  4
	u8  						_pad0[3];					//  5
	s16 						AreaValueTh;			//  8
	u16             OutrangeTimeTh;		// 10
	u8  						_pad1[4];					// 12
} t_POSX_EE;												// *** size: 16 byte ***

// ************************************************************

extern t_POSXvar POSXvar;

// ************************************************************

void POSX_EE_Init(void);

void POSX_Init(void);
void POSX_TaskMain(void);
void POSX_Task1ms(void);

void POSX_Update(void);

u8   POSX_IsUpdated(void);
u8   POSX_IsOutrange(void);
	
s16  POSX_GetAreaValue(u16 area_index); // satura a un valore che rimane nel range degli s16
s16  POSX_GetAreaCenter(u16 area_index);

#endif
