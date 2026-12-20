#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_g_7000001c[];
extern u32 av1_g_70000014[];
extern u32 av1_g_70000018[];
extern u32 av1_g_70000020[];
#define SPR(o) (*(volatile u32 *)av1_g_700000##o)
extern s32 av1_g_0042cba0;
extern s32 av1_g_0042cb94;
extern s32 av1_g_0042cb9c;
extern void av1_fn_0038b710(s32 a0);

typedef union { u32 v; ps2_u128 q; } F2;

s32 func_002233A0(void) {
    u32 tadr;
    u32 fb;
    s32 cnt;
    F2 t;

    if (SPR(1c) != 0) {
    SPR(14) = SPR(1c);
    av1_g_0042cba0 = 1;
    SPR(18) = SPR(20);
    SPR(1c) = 0;
    SPR(20) = 0;
    tadr = SPR(14);
    av1_fn_0038b710(0);
    av1_g_0042cb94 += 1;
    *(volatile u32 *)PS2_PTR(0x10009020) = 0;
    *(volatile u32 *)PS2_PTR(0x10009030) = tadr;
    PS2_EE_SYNC();
    PS2_EE_SYNC_P();
    PS2_VU0_CFC2(fb, 28);
    fb |= 0x800;
    PS2_VU0_CTC2(fb, 28);
    PS2_EE_MFC0_COUNT_NV(cnt);
    *(volatile u32 *)PS2_PTR(0x10009000) = 0x1c5;
    t.v = (u32)cnt;
    av1_g_0042cb9c = cnt;
    (void)t;
    return 1;
    }
    return 0;
}
