#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001be1d8(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern s32 av1_fn_002a8610(u8 *a0, u8 *a1, u8 *a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 s0);
extern u8 av1_g_004262f0[];
extern u8 av1_g_00426300[];

#define W_1d3d10(p, o) (*(s32 *)((p) + (o)))
#define P_1d3d10(p, o) (*(u8 **)((p) + (o)))
#define F_1d3d10(p, o) (*(f32 *)((p) + (o)))

void func_001D3D10(u8 *s) {
    u8 *o;
    if (*(u8 *)(s + 0x16c) & 1) {
        W_1d3d10(s, 0x164) = 0;
        W_1d3d10(s, 0x16c) &= ~1;
    }
    o = P_1d3d10(s, 0);
    {
        b32 hit = W_1d3d10(P_1d3d10(o, 0x3e48), 0x320) == 0x14;
        if (hit) av1_fn_001be1d8(o, av1_g_004262f0, 1, 0);
    }
    if (F_1d3d10(s, 0x150) <= 0.0f) {
        F_1d3d10(s, 0x150) = F_1d3d10(P_1d3d10(s, 0x9c), 0x2ec);
    } else {
        u8 *p = P_1d3d10(s, 0x9c) + 0xe8;
        F_1d3d10(s, 0x150) = F_1d3d10(s, 0x150) + F_1d3d10(p, 0x204);
        if (F_1d3d10(p, 0x20c) * 0.7f <= F_1d3d10(s, 0x150) && W_1d3d10(s, 0x174) == 0) {
            u8 *q = P_1d3d10(s, 0);
            W_1d3d10(s, 0x174) = av1_fn_002a8610(av1_g_00426300, q + 0x40, q + 0x80, 0, 0, 0, 0, 0, -1);
        }
    }
    {
        f32 lim = F_1d3d10(P_1d3d10(s, 0x9c), 0x2f4);
        if (lim < F_1d3d10(s, 0x150)) {
            F_1d3d10(s, 0x150) = lim;
        }
    }
}
