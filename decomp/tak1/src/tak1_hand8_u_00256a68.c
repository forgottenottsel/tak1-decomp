#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_003e5700[];
typedef struct { s32 w; s32 h; } Scr;
extern s32 av1_gp_00428ad0;
extern void av1_fn_003949b0(void);
extern s32 av1_gp_00428ad4;
extern u32 av1_g_0042cc3c;

typedef struct { u64 d; u64 r; } GQ;

static __inline__ void pN(u64 val, u64 reg) {
    s32 i;
    GQ *q;
    if (av1_gp_00428ad0 == 32) av1_fn_003949b0();
    i = av1_gp_00428ad0;
    q = (GQ *)PS2_PTR((i << 4) + av1_gp_00428ad4);
    q->r = reg;
    q->d = val;
    av1_gp_00428ad0 = i + 1;
}

void func_00256A68(s32 n, s32 u, s32 v, s32 du, s32 dv, s32 su, s32 x, s32 y, s32 dx, s32 dy, s32 sx, s32 u0, s32 v0) {
    s32 i;
    s32 uu;
    s32 xx;
    du <<= 4;
    dv <<= 4;
    su <<= 4;
    dx <<= 4;
    dy <<= 4;
    sx <<= 4;
    uu = u << 4;
    xx = x << 4;
    for (i = 0; i < n; i++) {
        s32 V = v;
        s32 U = uu + u0;
        s32 X0 = (((0x1000 - ((Scr *)av1_g_003e5700)->w) / 2) << 4) + xx;
        s32 Y0 = (((0x1000 - ((Scr *)av1_g_003e5700)->h) / 2) << 4) + y;
        s32 X1 = X0 + dx;
        s32 Y1 = Y0 + dy;
        s32 V1;
        s32 U1 = U + du;
        V += v0;
        V1 = V + dv;
        pN((u64)U | ((u64)V << 16), 3);
        pN((u64)X0 | ((u64)Y0 << 16) | ((u64)av1_g_0042cc3c << 32), 5);
        pN((u64)U1 | ((u64)V1 << 16), 3);
        pN((u64)X1 | ((u64)Y1 << 16) | ((u64)av1_g_0042cc3c << 32), 5);
        uu += du + su;
        xx += dx + sx;
    }
}
