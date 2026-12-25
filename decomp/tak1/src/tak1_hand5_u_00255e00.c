#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428ad0;
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;
extern void av1_fn_0039abb0(s32 *p0, const s32 *p1);
extern void av1_fn_00256a68(u32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 s0, s32 s1, s32 s2, s32 s3, s32 s4);
extern u32 av1_g_0042cc38;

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

typedef struct { u64 d; u64 r; } GQ;

static __inline__ void putS(u64 val, u64 reg) {
    s32 i;
    GQ *q;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    q = (GQ *)PS2_PTR((i << 4) + av1_gp_00428ad4);
    q->r = reg;
    q->d = val;
    av1_gp_00428ad0 = i + 1;
}

void func_00255E00(u32 a0, u32 a1, s32 a2, u8 a3, s32 t0) {
    s32 out[4];
    s32 in[4];
    putS(0, 0x3f);
    PUSH((u64)(a0 >> 5) | ((u64)(a1 >> 6) << 16) | ((u64)a3 << 24) | ((u64)av1_g_0042cc38 << 32), 0x4c);
    in[0] = (t0 << 6) | 0x106;
    av1_fn_0039abb0(out, in);
    PUSH((u32)out[0], 0);
    av1_fn_00256a68(a1 >> 5, 0, 0, 0x20, a2, 0, 0, 0, 0x20, a2, 0, 8, 8);
}
