#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_00428ad0;
extern s32 av1_g_00428ad4;
extern u8 av1_fn_003956d0(void);
extern u8 av1_g_003e58b0[];
extern u8 av1_g_004371b0[];
extern u8 av1_g_004371f8[];
extern void av1_fn_003949b0(void);
extern u8 av1_g_70002380[];

static __inline__ void PUSH(u64 d, u64 r) {
    s32 n;
    u64 *p;
    if (av1_g_00428ad0 == 32) av1_fn_003949b0();
    n = av1_g_00428ad0;
    p = (u64 *)PS2_PTR(n * 16 + av1_g_00428ad4);
    n++;
    p[0] = d;
    p[1] = r;
    av1_g_00428ad0 = n;
}

void func_0028E8F0(s32 a0, f32 f12) {
    s32 o;
    s32 vt;
    if (av1_fn_003956d0() != 0) return;
    if (*(u8 *)PS2_PTR(a0 + 1) & 2) {
        u8 *t = av1_g_004371f8;
        if (t[8] == 0 && (*(s32 *)t != 0 || *(s32 *)(t + 4) != 0)) {
            u8 *s = av1_g_003e58b0;
            u64 d;
            *(s32 *)(t + 4) = 0;
            *(s32 *)t = 0;
            d = *(u64 *)(s + 0x10) | 0x100000000ULL;
            *(s16 *)(s + 0x66) = 0;
            *(u64 *)(s + 0x10) = d;
            PUSH(d, 0x4e);
        }
    }
    av1_g_004371b0[0x50] = 1;
    o = *(s32 *)PS2_PTR(a0 + 0x78);
    vt = *(s32 *)PS2_PTR(o);
    PS2_CALLFN(void, (s32, s32, u8 *, f32), *(s32 *)PS2_PTR(vt + 0x14))(o + *(s16 *)PS2_PTR(vt + 0x10), a0, av1_g_70002380, f12);
    av1_g_004371b0[0x50] = 0;
}
