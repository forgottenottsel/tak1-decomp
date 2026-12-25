#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_00428ad0;
extern s32 av1_g_00428ad4;
extern u8 av1_g_003e5700[];
extern u8 av1_g_003e58b0[];
extern void av1_fn_003949b0(void);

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

void func_0024F668(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 *s = av1_g_003e58b0;
    u8 *g;
    u64 d;
    u64 xy;
    d = (u64)(a0 >> 5) | ((u64)(a1 >> 6) << 16) | ((u64)a3 << 24);
    *(u64 *)(s + 0x8) = d;
    pD(d, 0x4c);
    g = av1_g_003e5700;
    *(u32 *)(g + 0x94) = a1;
    *(u32 *)(g + 0x98) = a2;
    xy = (u64)((0x800 - (a1 >> 1)) << 4) | ((u64)((0x800 - (a2 >> 1)) << 4) << 32);
    *(u64 *)(s + 0x28) = xy;
    pD(xy, 0x18);
}
