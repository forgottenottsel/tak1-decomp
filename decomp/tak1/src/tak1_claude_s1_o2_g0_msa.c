#include "ps2_types.h"

extern s32 av1_fn_0021d208(s32 a0);
extern s32 av1_g_0042c318;
extern s32 av1_g_0042c340;
extern s32 av1_g_0042d1bc;
extern s32 av1_g_0042d1c0;
extern s32 av1_g_0042d1c4;
extern s32 av1_g_0042d1c8;
extern s32 av1_g_0042d1cc;
extern s32 av1_g_0042d1d0;
extern s32 av1_g_0042d1d4;
extern s32 av1_g_0042d1d8;
extern s32 av1_g_0042d1dc;
extern s32 av1_g_0042d1e0;
extern s32 av1_g_0042d1e4;
extern s32 av1_g_0042d1e8;
extern s32 av1_g_0042d1ec;
extern s32 av1_g_0042d1f0;
extern s32 av1_g_0042d1f4;
extern void av1_fn_00377fb8(void *self, s32 val, s32 which);
extern void av1_fn_00378008(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void av1_fn_0037ab40(void *a0);

void func_0037A968(void *arg0, u8 *a1) {
    av1_fn_0037ab40(arg0);
    av1_fn_00378008(a1, av1_g_0042d1bc, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1c0, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1c4, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1d0, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1d4, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1d8, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1c8, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1cc, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1dc, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1e0, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1e4, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1e8, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1ec, 0xAE, 1);
    av1_fn_00378008(a1, av1_g_0042d1f0, 0xAE, 1);
    av1_fn_00377fb8(a1, av1_g_0042d1f4, 0);
    if (*((s32 *)((u8 *)arg0 + 0x58)) == 0) {
        *((s32 *)((u8 *)arg0 + 0x58)) = av1_fn_0021d208(av1_g_0042c340 * 4);
    }
    if (*((s32 *)((u8 *)arg0 + 0x54)) == 0) {
        *((s32 *)((u8 *)arg0 + 0x54)) = av1_fn_0021d208(av1_g_0042c318 * 4);
    }
    *((s32 *)((u8 *)arg0 + 0x50)) = 0;
}
