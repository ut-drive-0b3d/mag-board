#ifndef __BASETYPES_H
#define __BASETYPES_H	

#include <stdint.h>
#include "stm32f4xx.h"

#define PORT_NULL (GPIO_TypeDef*)0

// ****************************************************************************

// alcuni di questi nomi sono troppo brevi !!!
// controllare e eventualmente rivederli come fatto per t_ActionValue

typedef enum {
  OFF = 0,
  ON
} t_ENABLE;

typedef enum {
  NOT_TRIGGERED = 0,
  TRIGGERED
} t_TRIGGER;

typedef enum {
  LEVEL__LOW = 0,
  LEVEL__HIGH,
} t_LEVEL;

typedef enum {
  FALSE = 0,
  TRUE
} t_BOOL;

typedef enum {
	ACTION_VALUE__NONE 	= 0,
	ACTION_VALUE__GO 	 	= 0xA5 // = 165
} t_ActionValue;

typedef enum {
	SAVE_EE__NONE 		= 0,
	SAVE_EE__GO 	 		= 0x8E 
} t_SaveValue;



typedef uint8_t  u8;
typedef int8_t   s8;
typedef uint16_t u16;
typedef int16_t  s16;
typedef uint32_t u32;
typedef int32_t  s32;

typedef u8                  CHAR; // da usare per il tool, specificare sempre il size fra []

/** \brief Boolean true value. */
#define BLT_TRUE       (1)
/** \brief Boolean false value. */
#define BLT_FALSE      (0)
/** \brief NULL pointer value. */
#define BLT_NULL       ((void *)0)

typedef unsigned char   blt_bool;                     /**<  boolean type               */
typedef char            blt_char;                     /**<  character type             */
typedef unsigned long   blt_addr;                     /**<  memory address type        */
typedef unsigned char   blt_int8u;                    /**<  8-bit unsigned integer     */
typedef signed char     blt_int8s;                    /**<  8-bit   signed integer     */
typedef unsigned short  blt_int16u;                   /**< 16-bit unsigned integer     */
typedef signed short    blt_int16s;                   /**< 16-bit   signed integer     */
typedef unsigned int    blt_int32u;                   /**< 32-bit unsigned integer     */
typedef signed int      blt_int32s;                   /**< 32-bit   signed integer     */

#endif
