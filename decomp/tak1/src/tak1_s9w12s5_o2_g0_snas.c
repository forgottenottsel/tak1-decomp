#include "ps2_types.h"

extern s16 av1_s9w12s5_fn_002b3728(s32 a0);
extern s16 av1_s9w12s5_fn_002b3760(s32 a0);
extern s32 av1_s9w12s5_fn_002b36e8(s32 a0);
extern u16 av1_s9w12s5_fn_00253cd0(u8 *a0, s32 a1);
extern u16 av1_s9w12s5_fn_002b36b0(s32 a0);
extern u32 av1_s9w12s5_fn_0025c9a0(u16 id);
extern u8 *av1_s9w12s5_fn_00253ce8(u8 *p0);
extern u8 av1_s9w12s5_g_00441408[];
extern void av1_s9w12s5_fn_002b3808(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);

void av1_s9w12s5_002b3868(u8 *arg0, s32 arg1) {
    s32 off = arg1 * 0x10;
    u8 *g = av1_s9w12s5_g_00441408;

    av1_s9w12s5_fn_002b3808(
        arg0,
        (f32)*(s16 *)(off + (size_t)av1_s9w12s5_fn_00253ce8(*(u8 **)(g + 0x28))),
        (f32)*(s16 *)(off + (size_t)av1_s9w12s5_fn_00253ce8(*(u8 **)(g + 0x28)) + 2),
        (f32)av1_s9w12s5_fn_002b3728(arg1),
        (f32)av1_s9w12s5_fn_002b3760(arg1),
        (f32)av1_s9w12s5_fn_002b36e8(arg1),
        (f32)(s16)av1_s9w12s5_fn_0025c9a0(av1_s9w12s5_fn_00253cd0(*(u8 **)(g + 0x28), av1_s9w12s5_fn_002b36b0(arg1))));
}
