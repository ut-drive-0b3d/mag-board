#ifndef UTILS_H
#define UTILS_H

#include "basetypes.h"

u16 read_u16_le(const u8 *bytes);
u32 read_u32_le(const u8 *bytes);
void write_u16_le(u8 *bytes, u16 value);
void write_u32_le(u8 *bytes, u32 value);

void array_s16_sort(s16 *v, u8 len);
void array_u16_sort(u16 *v, u8 len);

void struct_to_zero(u8 *p, u32 len);
void copy_struct(u8 *dst, const u8 *src, u32 len);

#endif
