#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00428ad0;
extern s32 av1_g_00428ad4;
extern void av1_fn_003949b0(void);
extern s32 av1_fn_0024dea8(void);
extern u8 av1_g_003e5700[];
extern u8 av1_g_003e58b0[];

typedef struct { s32 w; s32 h; u8 p0[0x48]; u32 fb[2]; s32 cur; u8 p1[0x1c]; u32 psm[2]; u8 p2[4]; u32 bg; s32 bias; } Scr;
typedef struct { u64 d; u64 r; } GQ;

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

static __inline__ void sR(u64 val, u64 reg) {
    s32 i;
    GQ *q;
    if (av1_g_00428ad0 == 32) av1_fn_003949b0();
    i = av1_g_00428ad0;
    q = (GQ *)PS2_PTR((i << 4) + av1_g_00428ad4);
    q->r = reg;
    q->d = val;
    av1_g_00428ad0 = i + 1;
}

static __inline__ void sD(u64 val, u64 reg) {
    s32 i;
    GQ *q;
    if (av1_g_00428ad0 == 32) av1_fn_003949b0();
    i = av1_g_00428ad0;
    q = (GQ *)PS2_PTR((i << 4) + av1_g_00428ad4);
    q->d = val;
    q->r = reg;
    av1_g_00428ad0 = i + 1;
}

void func_0024E9E0(void) {
    u8 *g = av1_g_003e5700;
    s32 sel;
    if (*(s32 *)(g + 0x84) == 0) return;
    sel = *(s32 *)(g + 0x58) ^ 1;
    if (av1_fn_0024dea8() != 0) sel = 0;
    pR(((u64)*(u32 *)(g + 0x84) << 32) | 0x64, 0x42);
    pR(0x8000000080UL, 0x3b);
    pR(0, 0x49);
    pR(5, 8);
    pR(0, 0x4a);
    pR(0x30000, 0x47);
    pR((u64)((Scr *)g)->fb[sel] | ((u64)(((*(s32 *)g + 0x3f) >> 6) & 0x3f) << 14) | ((u64)((Scr *)g)->psm[sel] << 20) | 0x2a8000000UL, 6);
    pR(0x100000261UL, 0x14);
    pR(0x156, 0);
    pR(0x3f80000080808080UL, 1);
    { u64 c = (u32)(*(s32 *)(g + 0x88) + 8); pR(c | (c << 16), 3); }
    pR((u64)(0x8000 - *(s32 *)g * 8) | ((u64)(0x8000 - *(s32 *)(g + 4) * 8) << 16) | 0x271000000000UL, 5);
    pR((u64)(u32)(-*(s32 *)(g + 0x88) + *(s32 *)g * 16 + 8) | ((u64)(u32)(-*(s32 *)(g + 0x88) + *(s32 *)(g + 4) * 16 + 8) << 16), 3);
    pR((u64)(*(s32 *)g * 8 + 0x8000) | ((u64)(*(s32 *)(g + 4) * 8 + 0x8000) << 16) | 0x271000000000UL, 5);
    pR(*(u64 *)av1_g_003e58b0, 0x47);
    pR(*(u64 *)(av1_g_003e58b0 + 0x18), 0x42);
    pR(*(u64 *)(av1_g_003e58b0 + 0x20), 0x3b);
    av1_fn_003949b0();
}
