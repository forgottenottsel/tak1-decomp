#include "ps2_types.h"

extern const f32 av1_g_0042a2c8;
extern u8 *av1_fn_002d64d8(u8 *dst, u8 *src);
extern u8 av1_g_004127d8[];

u8 *func_002D5928(u8 *self, u8 *src) {
    *(u8 **)(self + 0x14) = av1_g_004127d8;
    av1_fn_002d64d8(self, src);
    *(u8 **)(self + 0x68) = src; *(s32 *)(self + 0x70) = 0; *(f32 *)(self + 0x6c) = av1_g_0042a2c8;
    *(s32 *)(self + 0x74) = 0;
    *(s32 *)(self + 0x78) = 0;
    *(s32 *)(self + 0x7c) = 0;
    *(s32 *)(self + 0x80) = 0;
    return self;
}
