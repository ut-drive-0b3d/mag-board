#include "Checksum16.h"
#include "utils.h"

u16 Checksum16_Calculate(const u8 *buffer, u32 len)
{
  u16 checksum = 0;
  for (u32 i = 0; i < len; i++)
  {
    // Fold the high nibble before reducing the byte with polynomial 0x1021.
    u32 folded = (checksum >> 8) ^ buffer[i];
    folded ^= folded >> 4;
    checksum = (u16)((checksum << 8) ^ (folded << 12) ^ (folded << 5) ^ folded);
  }
  return checksum;
}

u8 Checksum16_VerifyBuffer(const u8 *buffer, u32 len)
{
  if (len < 4)
    return 0;

  u32 data_len = len - sizeof(u16);
  return Checksum16_Calculate(buffer, data_len) == read_u16_le(buffer + data_len);
}

void Checksum16_Append(u8 *buffer, u32 len)
{
  write_u16_le(buffer + len, Checksum16_Calculate(buffer, len));
}
