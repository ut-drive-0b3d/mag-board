#ifndef CHECKSUM16_H
#define CHECKSUM16_H

#include "basetypes.h"

u16 Checksum16_Calculate(const u8 *buffer, u32 len);

/* len includes the final two checksum bytes in EEPROM little-endian order. */
u8 Checksum16_VerifyBuffer(const u8 *buffer, u32 len);

/* len counts the data bytes before the little-endian checksum. */
void Checksum16_Append(u8 *buffer, u32 len);

#endif
