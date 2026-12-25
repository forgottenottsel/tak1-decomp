#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428ad0;
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;
extern void av1_fn_0039abb0(s32 *p0, const s32 *p1);
extern void av1_fn_00256a68(u32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3,
                            u32 s0, s32 s1, s32 s2, s32 s3, s32 s4);
extern u32 av1_g_0042cc38;

typedef struct { u64 d; u64 r; } GQ;

static __inline__ void pR(u64 val, u64 reg) {
    s32 i;
    s32 pk;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    pk = (i << 4) + av1_gp_00428ad4;
    *(u64 *)PS2_PTR(pk + 8) = reg;
    *(u64 *)PS2_PTR(pk) = val;
    av1_gp_00428ad0 = i + 1;
}

static __inline__ void pD(u64 d, u64 r) {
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

static __inline__ void sR(u64 val, u64 reg) {
    s32 i;
    GQ *q;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    q = (GQ *)PS2_PTR((i << 4) + av1_gp_00428ad4);
    q->r = reg;
    q->d = val;
    av1_gp_00428ad0 = i + 1;
}

static __inline__ void sD(u64 val, u64 reg) {
    s32 i;
    GQ *q;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    q = (GQ *)PS2_PTR((i << 4) + av1_gp_00428ad4);
    q->d = val;
    q->r = reg;
    av1_gp_00428ad0 = i + 1;
}

void func_00256820(u32 dbp, u32 dbw, s32 a2, u8 dpsm, u32 sbp, u32 sbw, s32 t2, u8 spsm,
                   u8 tfx, s32 s1, s32 s2) {
    u64 q;
    s32 in;
    s32 out[4];
    sR(0, 0x3f);
    q = (u64)(sbp >> 5) | ((u64)(sbw >> 6) << 16) | ((u64)spsm << 24) | ((u64)av1_g_0042cc38 << 32);
    pR(q, 0x4c);
    q = (u64)dbp | ((u64)(dbw >> 6) << 14) | ((u64)dpsm << 20) | 0x6a8000000UL;
    pD(q, 6);
    in = (tfx << 6) | 0x116;
    av1_fn_0039abb0(out, &in);
    pD((u32)out[0], 0);
    av1_fn_00256a68(dbw >> 5, 0, 0, 0x20, a2, 0, 0, 0, sbw / (dbw >> 5), t2, 0, s1, s2);
    pD(0, 0x3f);
}
