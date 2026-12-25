#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_0042ccc4;
extern void av1_fn_00394cb8(u32 v);
extern void av1_fn_00257c30(void);
extern void av1_fn_00394bf8(void);
extern void av1_fn_002575a8(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern u8 av1_g_004371f8[];
extern u8 av1_g_003e58b0[];
extern s32 av1_g_00428ad0;
extern void av1_fn_003949b0(void);
extern s32 av1_g_00428ad4;
extern u8 av1_g_0043727c[];
extern u8 av1_g_0043730c[];
extern u8 av1_g_0043f8c0[];
extern void av1_fn_00276138(s32 a0, u8 *a1);
extern void av1_fn_00257cf8(void);


static __inline__ void pR(u64 val, u64 reg) {
    s32 i;
    s32 pk;
    if (av1_g_00428ad0 == 32) av1_fn_003949b0();
    i = av1_g_00428ad0;
    pk = (i << 4) + av1_g_00428ad4;
    *(u64 *)PS2_PTR(pk + 8) = reg;
    *(u64 *)PS2_PTR(pk) = val;
    av1_g_00428ad0 = i + 1;
}

static __inline__ void pD(u64 d, u64 r) {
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

void func_00276E20(void) {
    u64 d;
    if (av1_g_0042ccc4 == 0) return;
    av1_fn_00394cb8(0);
    av1_fn_00257c30();
    av1_fn_00394bf8();
    av1_fn_002575a8(0.0f, 1.0f, 0.0f, 1.0f, -0.01f, 1.0f);
    {
        u8 *t = av1_g_004371f8;
        if (t[8] == 0 && (*(s32 *)t != 0 || *(s32 *)(t + 4) != 0)) {
            u8 *s = av1_g_003e58b0;
            *(s32 *)(t + 4) = 0;
            *(s32 *)t = 0;
            d = *(u64 *)(s + 0x10) | 0x100000000UL;
            *(s16 *)(s + 0x66) = 0;
            *(u64 *)(s + 0x10) = d;
            pD(d, 0x4e);
        }
    }
    {
        u8 *s = av1_g_003e58b0;
        s32 one = 1;
        u64 d;
        u16 sv;
        d = (*(u64 *)s & ~0x60000UL) | 0x20000;
        sv = *(u16 *)(s + 0x64);
        *(u16 *)(s + 0x64) = one;
        *(u64 *)s = d;
        pR(d, 0x47);
        *(u16 *)(s + 0x64) = sv;
    }
    {
        u8 *t = av1_g_0043727c;
        if (t[8] == 0 && (*(s32 *)t != 0 || *(s32 *)(t + 4) != 0)) {
            *(s32 *)(t + 4) = 0;
            *(s32 *)t = 0;
            d = *(u64 *)av1_g_003e58b0 & ~1UL;
            *(u64 *)av1_g_003e58b0 = d;
            pR(d, 0x47);
        }
    }
    {
        u8 *t = av1_g_0043730c;
        if (t[8] == 0) *(s32 *)(t + 4) = 0;
    }
    av1_fn_00276138(1, av1_g_0043f8c0);
    av1_fn_00276138(0, (u8 *)PS2_PTR(PS2_ADDR(av1_g_0043f8c0) - 0x10));
    av1_fn_00394cb8(0);
    av1_fn_00257cf8();
}
