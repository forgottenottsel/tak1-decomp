#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00441550[];
extern void av1_fn_002a29c8(s32 idx);
extern u8 av1_g_004371f8[];
extern s32 av1_g_00428ad0;
extern u8 av1_g_003e58b0[];
extern void av1_fn_003949b0(void);
extern s32 av1_g_00428ad4;
extern u8 av1_g_004371b0[];
extern s32 av1_fn_002ae1c8(void);
extern s32 av1_fn_0028a750(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00258630(s32 a0, u8 *a1, u8 *a2, s32 a3);
extern u8 av1_g_70002300[];
extern u8 av1_g_70002280[];
extern void av1_fn_002a2a00(s32 idx);

static __inline__ u8 *BA(u8 *g) { return g; }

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

void func_002B5090(void) {
    s32 p;
    if (*(s32 *)(BA(av1_g_00441550) + 0xc) == 0) return;
    av1_fn_002a29c8(0);
    {
        u8 *t = av1_g_004371f8;
        if (t[8] == 0 && (*(s32 *)t != 0 || *(s32 *)(t + 4) != 0)) {
            u8 *s = av1_g_003e58b0;
            u64 d;
            *(s32 *)(t + 4) = 0;
            *(s32 *)t = 0;
            d = *(u64 *)(s + 0x10) | 0x100000000UL;
            *(s16 *)(s + 0x66) = 0;
            *(u64 *)(s + 0x10) = d;
            PUSH(d, 0x4e);
        }
    }
    p = *(s32 *)(BA(av1_g_00441550) + 0xc);
    av1_g_004371b0[0x50] = 1;
    while (p != 0) {
        s32 q;
        s32 c = p;
        p = *(s32 *)PS2_PTR(p + 4);
        if ((*(u16 *)PS2_PTR(c + 8) & 0xc) != 0xc) continue;
        q = *(s32 *)PS2_PTR(c + 0x80);
        if (q != 0 && *(f32 *)PS2_PTR(q) == 0.0f) continue;
        if (av1_fn_0028a750(av1_fn_002ae1c8() + 0xa0, c + 0x4c, 0) == 0) continue;
        av1_fn_00258630(*(s32 *)PS2_PTR(c + 0x44), av1_g_70002300, av1_g_70002280, 0);
    }
    av1_fn_002a2a00(0);
    av1_g_004371b0[0x50] = 0;
}
