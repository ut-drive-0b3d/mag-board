#ifndef __MAG_H
#define __MAG_H

#include "basetypes.h"

#define I_MUX_MAX 					8
#define MUX_NUM 						5

#define MAG_ZEROS_MUX_NUM   I_MUX_MAX * MUX_NUM /* = 40 */
#define MAG_ZEROS_EXT_NUM   4

#define MAG_ZEROS_TOT       MAG_ZEROS_MUX_NUM + MAG_ZEROS_EXT_NUM /* = 44 */

extern const u16 MagZerosMuxNum;
extern const u16 MagZerosExtNum;
extern const u16 MagZerosTot;

typedef struct {
	s16 Zeros [MAG_ZEROS_TOT];
	s16 Delta [MAG_ZEROS_TOT]; 	// differenza fra max e min rilevato durante la calibrazione
	s16 Out   [MAG_ZEROS_TOT]; 	// valore che mi indica di quanto esco dal min o dal max (0: sono nel range)
} t_MAGvar;

extern __IO t_MAGvar MAGvar;

// ***

typedef struct {
	u16 Value [MAG_ZEROS_TOT];	//   0
	u16 Min   [MAG_ZEROS_TOT];	//  88
	u16 Max   [MAG_ZEROS_TOT];	// 176
} t_MAG_EE_Calib;							// *** size: 264 byte ***

typedef struct {
	u8 MuxCentral;	// valore del filtro per i sensori centrali
	u8 MuxOuter;		// valore del filtro per gli 8 sensori ai 2 estremi
	u8 Ext;					// valore del filtro per i 4 sensori "ext"
} t_MAG_EE_Filter;

typedef struct {
	s16               Offset[MAG_ZEROS_TOT];  //  0 valore settato dall'utente che viene aggiunto (+) allo zero calcolato
  t_MAG_EE_Filter 	kFilter;	              // 88
	u8                CalibTime;	            // 91 durata della calibrazione in decimi di secondo
} t_MAG_EE_User;                            // *** size: 92 byte ***

#define MAG_EE_REV   0x0100
typedef struct {  
	t_MAG_EE_Calib 		Calib;			//   0
	t_MAG_EE_User     User;				// 264	
} t_MAG_EE;											// *** size: 356 byte ***

// ***

void MAG_EE_Init(void);

void MAG_Init(void);
void MAG_Task1ms(void);
void MAG_SetUpdateOffsetFlag(void);
u8   MAG_CalcZeros(void);
s16  MAG_GetZero(u16 i);
s8   MAG_GetZeroExt(u16 i);

#endif
