#include "ps2_types.h"

extern s32 av1_fn_002c7188(void *src, void *dst, s32 size, s32 room);
extern s32 av1_fn_00380e38(void *dst, s32 val, u32 len);
extern s32 av1_fn_002878b0(void *data, s32 size, s32 seed);
extern s32 av1_g_0042a0c8[];

typedef struct {
    s32 magic;
    s32 raw_size;
    s32 packed_size;
    s32 raw_crc;
    s32 packed_crc;
} PackHeader_2c7210;

/* Compresses src into dst behind a header with both sizes and checksums; returns the total size. */
s32 func_002C7210(void *src, s32 size, u8 *dst, s32 room) {
    PackHeader_2c7210 *header = (PackHeader_2c7210 *)(void *)dst;
 
    s32 packed;

    dst += sizeof(PackHeader_2c7210);
    packed = av1_fn_002c7188(src, dst, size, room - (s32)sizeof(PackHeader_2c7210));
    av1_fn_00380e38(header, 0, sizeof(PackHeader_2c7210));
    header->magic = av1_g_0042a0c8[0];
    header->raw_size = size;
    header->raw_crc = av1_fn_002878b0(src, size, 0);
    header->packed_size = packed;
    header->packed_crc = av1_fn_002878b0(dst, packed, 0);
    return packed + (s32)sizeof(PackHeader_2c7210);
}
