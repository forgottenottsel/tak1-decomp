#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00428ad0;
extern s32 av1_g_00428ad4;
extern void av1_fn_003949b0(void);
extern u8 av1_g_004410ff[];
extern u8 av1_g_004371f8[];
extern u8 av1_g_003e58b0[];
extern u8 av1_g_003e5700[];

typedef struct { u64 q[12]; u32 z; s16 k; s16 on; } Gs;
typedef struct { s32 a; s32 b; u8 lock; } Zt;
typedef struct { s32 w; s32 h; u8 p0[0x8c]; u32 sw; u32 sh; } Scr;
static __inline__ u64 XYZ(u32 x, u32 y, u32 z) { return (u64)x | ((u64)y << 16) | ((u64)z << 32); }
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

void func_0024F880(u32 flags, u8 *c) {
    u64 d;
    u32 x;
    u32 y;
    u64 m;
    if (av1_g_004410ff[0] != 0) flags |= 1;
    if (flags == 0) return;
    if (flags & 2) {
        s32 k = 1;
        if (((Zt *)av1_g_004371f8)->lock == 0 && (((Zt *)av1_g_004371f8)->a != 0 || ((Zt *)av1_g_004371f8)->b != k)) {
            u8 *w = av1_g_003e58b0;
            u64 e;
            ((Zt *)av1_g_004371f8)->b = k;
            ((Zt *)av1_g_004371f8)->a = 0;
            e = *(u64 *)(w + 0x10) & ~0x100000000UL;
            *(s16 *)(w + 0x66) = k;
            *(u64 *)(w + 0x10) = e;
            pR(e, 0x4e);
        }
    }
    if (!(flags & 1)) {
        u8 *w = av1_g_003e58b0;
        pR(*(u64 *)(w + 8) | 0xffffffff00000000UL, 0x4c);
    }
    if (flags & 2) {
        u8 *w = av1_g_003e58b0;
        d = *(u64 *)(w + 0x10) & ~0x100000000UL;
        m = 0x30000;
    } else {
        u8 *w = av1_g_003e58b0;
        d = *(u64 *)(w + 0x10) | 0x100000000UL;
        m = 0x30000;
    }
    pR(d, 0x4e);
    pR(m, 0x47);
    pR(0, 0x49);
    pD(1, 0x1a);
    x = 0x800 - ((Scr *)av1_g_003e5700)->sw / 2;
    y = 0x800 - ((Scr *)av1_g_003e5700)->sh / 2;
    pR(6, 0);
    pR((u64)c[0] | ((u64)c[1] << 8) | ((u64)c[2] << 16) | ((u64)c[3] << 24), 1);
    pR((u64)(x << 4) | ((u64)(y << 4) << 16) | ((u64)((Gs *)av1_g_003e58b0)->z << 32), 5);
    pR((u64)c[0] | ((u64)c[1] << 8) | ((u64)c[2] << 16) | ((u64)c[3] << 24), 1);
    pR((u64)((x + ((Scr *)av1_g_003e5700)->sw) << 4) | ((u64)((y + ((Scr *)av1_g_003e5700)->sh) << 4) << 16) | ((u64)((Gs *)av1_g_003e58b0)->z << 32), 5);
    pR(((Gs *)av1_g_003e58b0)->q[1], 0x4c);
    pR(((Gs *)av1_g_003e58b0)->q[2], 0x4e);
    pR(((Gs *)av1_g_003e58b0)->q[0], 0x47);
    av1_fn_003949b0();
}
