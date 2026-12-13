#include "utils.h"

u16 read_u16_le(const u8 *bytes)
{
  return (u16)((u16)bytes[0] | ((u16)bytes[1] << 8));
}

u32 read_u32_le(const u8 *bytes)
{
  return (u32)bytes[0] | ((u32)bytes[1] << 8) |
         ((u32)bytes[2] << 16) | ((u32)bytes[3] << 24);
}

void write_u16_le(u8 *bytes, u16 value)
{
  bytes[0] = (u8)value;
  bytes[1] = (u8)(value >> 8);
}

void write_u32_le(u8 *bytes, u32 value)
{
  bytes[0] = (u8)value;
  bytes[1] = (u8)(value >> 8);
  bytes[2] = (u8)(value >> 16);
  bytes[3] = (u8)(value >> 24);
}

void array_u16_sort(u16 *v, u8 len)
{
  u8 exchanged;
  do
  {
    exchanged = 0;
    for (u8 i = 1; i < len; i++)
    {
      if (v[i - 1] > v[i])
      {
        u16 tmp = v[i - 1];
        v[i - 1] = v[i];
        v[i] = tmp;
        exchanged = 1;
      }
    }
  } while (exchanged);
}

void array_s16_sort(s16 *v, u8 len)
{
  u8 exchanged;
  do
  {
    exchanged = 0;
    for (u8 i = 1; i < len; i++)
    {
      if (v[i - 1] > v[i])
      {
        s16 tmp = v[i - 1];
        v[i - 1] = v[i];
        v[i] = tmp;
        exchanged = 1;
      }
    }
  } while (exchanged);
}

void struct_to_zero(u8 *p, u32 len)
{
  for (u32 i = 0; i < len; i++)
    p[i] = 0;
}

void copy_struct(u8 *dst, const u8 *src, u32 len)
{
  for (u32 i = 0; i < len; i++)
    dst[i] = src[i];
}
