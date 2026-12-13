#ifndef __SYSTEM_DATA_H
#define __SYSTEM_DATA_H

// ***

#include "system.h"
#include "buzzer.h"

// ***

// attenzione agli offset !!!
// devo essere a coppie di WORD !!!!!!!! [4 byte]

// ***

#define SYS_EE_REV   0x0100 /* 1.0 */
typedef struct {
	u8  BUZZER_EN:1;          //  0
	u8  AI_FIXED_VDDA:1;			//    se 1 -> nel calcolo dei mV uso un valore fisso
	u8  _pad0:6;              //
	u8  _pad1[3];							//  1
  u8  AI_SAMPLE_TO_SKIP;    //  4
  u8  AI_SAMPLE_NUM;        //  5 
  u8  AI_SAMPLE_DELETE;     //  6 
  u8  _pad2;  							//  7
	u8  _pad3[4];							//  8
	u8  _pad4[4];							// 12
} t_SYS_EE;                 // *** size: 16 byte ***

// ***

typedef struct {
	u32           uid[3];
  u16           FlashSize;	  		// dimensioni della flash in kByte
  s16           VrefIntCal;   		// raw della VrefInt a 30°C e con Vdda=3.3V  
  s16         	CpuTempX10;   		// in decimi di grado [°C x 10]
  u16           VddaCalc;     		// valore calcolato della Vdda
  u16           _pad0;
  u16         	BuzzerTime;
  t_BuzzerMode	BuzzerMode;
  u8          	CalibRunning;
  u8          	SensorReadMags;
  t_SaveValue  	SaveEE_Flag;
  u8						ResetCpu_Flag;
  t_ActionValue UpdateOffsetFlag;
	u16           AdcFixedVddaValue;
  u8           	AdcMagSampleNum;
	u8           	AdcMagSampleDelete;
} t_SYSTEM_DATA;

// ***

extern t_SYSTEM_DATA SYSTEM_DATA;

// ***

void SYSTEM_DATA_Init(void);

void SYS_EE_Init(void);

#endif
