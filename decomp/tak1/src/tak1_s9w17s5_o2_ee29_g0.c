#include "ps2_types.h"

extern s32 av1_s9w17s5_fn_00390260(void);
extern s32 av1_s9w17s5_g_003e7ba4;
extern s32 av1_s9w17s5_g_003e7bbc;
extern u8 av1_s9w17s5_g_0036ac00[];
extern void av1_s9w17s5_fn_0038d5c8(u32 idx, u32 fn, u32 arg);
extern void av1_s9w17s5_fn_00390218(void);

s32 av1_s9w17s5_0036ac40(void) {
    av1_s9w17s5_g_003e7ba4 = 1;
    av1_s9w17s5_fn_00390218();
    av1_s9w17s5_fn_0038d5c8(0x80000012U, (u32)(size_t)av1_s9w17s5_g_0036ac00, 0U);
    av1_s9w17s5_fn_00390260();
    av1_s9w17s5_g_003e7ba4 = 0;
    av1_s9w17s5_g_003e7bbc = 1;
    return 1;
}
