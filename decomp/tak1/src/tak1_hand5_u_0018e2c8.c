#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_0042c980[8];
extern u8 av1_g_00403880[];
extern u8 av1_g_00403860[];
extern u8 av1_g_00403798[];
extern u8 av1_g_00403928[];
extern s32 av1_fn_0030d7f8(s32 a0, void *a1);
extern void av1_fn_0018e4b8(s32 a0);
#define P(o) (*(void **)PS2_PTR(a0 + (o)))

s32 func_0018E2C8(s32 a0) {
    av1_fn_0030d7f8(a0, av1_g_0042c980);
    *(s32 *)PS2_PTR(a0 + 0x654) = 0;
    P(0x1f0) = av1_g_00403880;
    P(0x218) = av1_g_00403860;
    P(0x51c) = av1_g_00403798;
    P(0x30) = av1_g_00403928;
    *(s32 *)PS2_PTR(a0 + 0x658) = -1;
    av1_fn_0018e4b8(a0);
    return a0;
}
