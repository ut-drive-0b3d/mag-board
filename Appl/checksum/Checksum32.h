#ifndef CHECKSUM32_H
#define CHECKSUM32_H

#include "basetypes.h"

/* The STM32 CRC peripheral processes complete 32-bit words from an aligned buffer. */
u32 Checksum32_Calculate(const u8 *buffer, u32 len);

/* The checksum is stored in little-endian order after the data. */
/* len includes the checksum for VerifyBuffer and only the data for Append. */
u8 Checksum32_VerifyBuffer(const u8 *buffer, u32 len);
void Checksum32_Append(u8 *buffer, u32 len);

#endif
