#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00381438(const char *s);
extern u8 av1_g_004573c0[];
extern void *av1_fn_00380c84(s32 a0, s32 a1, s32 a2);

void func_0036E6C8(u8 *dst) {
    if (dst != 0) {
        s32 n;
        if ((u32)av1_fn_00381438((const char *)PS2_PTR(PS2_ADDR(av1_g_004573c0) | 0x20000000)) < 0x400) {
            n = av1_fn_00381438((const char *)PS2_PTR(PS2_ADDR(av1_g_004573c0) | 0x20000000));
        } else {
            n = 0x3ff;
        }
        av1_fn_00380c84(PS2_ADDR(dst), PS2_ADDR(av1_g_004573c0) | 0x20000000, n);
        dst[n] = 0;
    }
}
