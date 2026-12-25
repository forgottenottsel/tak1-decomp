#include "ps2_types.h"
extern u32 av1_g_00441200[];
extern void av1_fn_0021ccd8(u8 *a0, s32 a1);
extern void av1_fn_00380c84(u8 *a0, u8 *a1, s32 a2);
extern void av1_fn_0038b6e0(s32 a0);
struct S {
    u32 flags; u32 x4; u32 x8; u32 xc; u32 x10;
    u8 *base; u8 *cur; s32 rem;
};
#define G (*(struct S *)av1_g_00441200)
void func_0028DD98(s32 n) {
    if (G.flags & 2) {
        av1_fn_00380c84(G.cur, G.cur + n, G.rem - n);
        av1_fn_0038b6e0(0);
        if (G.flags & 8) {
            s32 left = (s32)(G.cur - G.base) + (G.rem - n);
            if (left != 0) {
                av1_fn_0021ccd8(G.base, left);
            }
        }
    } else {
        G.cur += n;
    }
    G.rem -= n;
}
