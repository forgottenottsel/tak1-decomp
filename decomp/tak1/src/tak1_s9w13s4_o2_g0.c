#include "ps2_types.h"

extern s32 av1_s9w13s4_fn_0036a260(void *dst, void *src, s32 len);
extern void av1_s9w13s4_fn_00380e38(void *dst, s32 val, u32 len);

s32 av1_s9w13s4_00369be0(void *a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1, void *t2, u32 t3, f32 f12) {
    *(s32 *)((u8 *)a0 + 0x30) = a1;
    *(s32 *)((u8 *)a0 + 0x3c) = a2;
    *(u32 *)((u8 *)a0 + 0x5c) = t3;
    *(s32 *)((u8 *)a0 + 0x0) = 0;
    *(s32 *)((u8 *)a0 + 0x2c) = 0;
    *(s32 *)((u8 *)a0 + 0x34) = 0;
    *(s32 *)((u8 *)a0 + 0x38) = 0;
    *(s32 *)((u8 *)a0 + 0x40) = 0;
    *(s32 *)((u8 *)a0 + 0x54) = 0;
    *(s32 *)((u8 *)a0 + 0x4c) = 0;
    *(s32 *)((u8 *)a0 + 0x50) = 0;
    *(s32 *)((u8 *)a0 + 0x48) = t0;
    *(s32 *)((u8 *)a0 + 0x44) = a3;
    *(void **)((u8 *)a0 + 0x58) = t2;
    *(f32 *)((u8 *)a0 + 0x60) = f12;
    av1_s9w13s4_fn_00380e38(t1, 0, t3);
    av1_s9w13s4_fn_0036a260(*(void **)((u8 *)a0 + 0x58), t1, (s32)t3);
    return 1;
}
