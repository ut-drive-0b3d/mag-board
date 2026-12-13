#include "Checksum32.h"
#include "crc.h"
#include "utils.h"

u32 Checksum32_Calculate(const u8 *buffer, u32 len)
{
  // HAL resets the CRC peripheral and feeds it one complete word at a time.
  return HAL_CRC_Calculate(&hcrc, (u32 *)buffer, len / sizeof(u32));
}

u8 Checksum32_VerifyBuffer(const u8 *buffer, u32 len)
{
  if (len < sizeof(u32))
    return 0;

  u32 data_len = len - sizeof(u32);
  return Checksum32_Calculate(buffer, data_len) == read_u32_le(buffer + data_len);
}

void Checksum32_Append(u8 *buffer, u32 len)
{
  write_u32_le(buffer + len, Checksum32_Calculate(buffer, len));
}
