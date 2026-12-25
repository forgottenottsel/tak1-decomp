#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428ad0;
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;
extern void av1_fn_00256820(u32 a0, u32 a1, s32 a2, u8 a3, u32 t0, u32 t1, s32 t2, u8 t3, u8 s0, s32 s1, s32 s2);

static __inline__ void put(u64 val, u64 reg) {
    s32 i;
    s32 pk;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    pk = (i << 4) + av1_gp_00428ad4;
    *(u64 *)PS2_PTR(pk + 8) = reg;
    *(u64 *)PS2_PTR(pk) = val;
    av1_gp_00428ad0 = i + 1;
}

static __inline__ void PUSH(u64 d, u64 r) {
    s32 n;
    u64 *p;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    n = av1_gp_00428ad0;
    p = (u64 *)PS2_PTR(n * 16 + av1_gp_00428ad4);
    n++;
    p[0] = d;
    p[1] = r;
    av1_gp_00428ad0 = n;
}

void func_00255FB8(f32 *v, s32 a1, s32 a2, s32 a3, u8 m) {
    f32 k;
    f32 a = v[1] / (v[1] + v[2]);
    f32 b = (v[1] + v[2]) / (v[0] + v[1] + v[2]);
    b *= 128.0f;
    k = a + -2.0f;
    k *= 16.0f;
    PUSH(((u64)(s32)b << 32) | 100, 0x42);
    av1_fn_00256820(a1, a2, a3, m, a1, a2, a3, m, 1, (u32)k, 0);
    av1_fn_00256820(a1, a2, a3, m, a1, a2, a3, m, 1, 0, (u32)k);
    put(0, 0x3f);
    put(0x8000000044UL, 0x42);
}
