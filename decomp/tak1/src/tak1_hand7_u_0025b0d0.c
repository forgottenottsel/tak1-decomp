#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_003e5700[];
extern u8 av1_g_003e58b0[];
extern u8 av1_g_004371d4[];
extern s32 av1_gp_00428b10;
extern s32 av1_gp_00428ad0;
extern s32 av1_gp_00428ad4;
extern s32 av1_fn_0024dea8(void);
extern u32 av1_fn_002126d0(f32 f12);
extern u64 av1_fn_0025c348(u32 tbp, u32 tbw, u32 psm, u32 tw, u32 th, u32 tcc, u32 tfx);
extern u64 av1_fn_00391538(f32 fa);
extern u16 av1_fn_00253ca0(void);
extern s32 av1_fn_00254670(void);
extern void av1_fn_0025c760(u32 id, u64 *p1, u64 *p2, u64 *p3, u64 *p4, u64 *p5);
extern void av1_fn_003949b0(void);

typedef struct { u64 q[12]; u32 z; } Gs;
typedef struct { s32 a; s32 b; u8 lock; } Zt;
typedef struct { u8 p0[0x58]; s32 cur; u32 t5c; u8 p1[0x10]; u32 t70; u8 p2[4]; u32 psm[2]; u8 p3[0x14]; u32 w; u32 h; } Scr;
typedef struct { u8 p0[0x10]; u64 tex1; u8 p1[8]; u64 tex0; u8 p2[0x58]; } Tx;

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

s32 func_0025B0D0(u8 *a0, s32 a1, s32 a2, f32 sc) {
    u64 r0;
    u64 r1;
    u64 r2;
    u64 r3;
    u64 r4;
    s32 id;
    u32 w;
    s32 sel;
    Tx *e;
    s32 ys;
    s32 xs;
    u64 v;
    if (a2 != 0) {
        id = *(s16 *)(a0 + 0xa);
        w = ((Scr *)av1_g_003e5700)->t5c;
    } else {
        id = *(s16 *)(a0 + 0xc);
        w = ((Scr *)av1_g_003e5700)->t70;
    }
    {
        u32 m = w & 0x1f;
        if (m) {
            u32 up = w + 0x20;
            w = up - m;
        }
    }
    ((Tx *)PS2_PTR((id << 7) + av1_gp_00428b10))->tex0 &= 0xffffffe000000000UL;
    sel = ((Scr *)av1_g_003e5700)->cur ^ 1;
    if (av1_fn_0024dea8() != 0) sel = 1;
    v = av1_fn_0025c348(w, av1_fn_002126d0((f32)((Scr *)av1_g_003e5700)->w * sc),
                         ((Scr *)av1_g_003e5700)->psm[sel],
                         av1_fn_002126d0((f32)((Scr *)av1_g_003e5700)->w * sc),
                         av1_fn_002126d0((f32)(((Scr *)av1_g_003e5700)->h + 0x100) * sc), 1, 0);
    e = (Tx *)PS2_PTR((id << 7) + av1_gp_00428b10);
    e->tex0 = v;
    {
        u64 l = av1_fn_00391538((f32)((Scr *)av1_g_003e5700)->w * sc - 2.0f) << 14;
        u64 k = av1_fn_00391538((f32)((Scr *)av1_g_003e5700)->h * sc - 2.0f) << 34;
        k |= 0xa;
        e->tex1 = l | k;
    }
    pR(0x30000, 0x47);
    pR(((Gs *)av1_g_003e58b0)->q[2] | 0x100000000UL, 0x4e);
    pR(0x20, 0x42);
    r0 = 0;
    r1 = 0;
    r2 = 0;
    r3 = 0;
    r4 = 0;
    av1_fn_0025c760((u16)id, &r0, &r1, &r2, &r3, &r4);
    pR((((r0 & 0x3fff) >> 5) | (((r0 >> 14) & 0x3f) << 16)) | (((r0 >> 20) & 0x3f) << 24), 0x4c);
    av1_fn_0025c760(av1_fn_00253ca0(), &r0, &r1, &r2, &r3, &r4);
    pR(r0, 0x6);
    pR(r1, 0x14);
    pR(r2, 0x8);
    xs = av1_fn_002126d0(2048.0f - (f32)((Scr *)av1_g_003e5700)->w * sc * 0.5f);
    ys = av1_fn_002126d0(2048.0f - (f32)((Scr *)av1_g_003e5700)->h * sc * 0.5f);
    pR(0x116, 0);
    pR(((u64)(u32)(ys << 4) << 32) | (u32)(xs << 4), 0x18);
    pR(0x80808080UL, 1);
    pR(0, 3);
    pR((u32)(xs << 4) | ((u64)(u32)(ys << 4) << 16), 5);
    pR((u32)(((Scr *)av1_g_003e5700)->w << 4) | ((u64)(u32)(((Scr *)av1_g_003e5700)->h << 4) << 16), 3);
    pR((u32)((xs + (s32)((f32)((Scr *)av1_g_003e5700)->w * sc)) << 4)
       | ((u64)(u32)((ys + (s32)((f32)((Scr *)av1_g_003e5700)->h * sc)) << 4) << 16)
       | ((u64)((Gs *)av1_g_003e58b0)->z << 32), 5);
    if (a1 != 0) {
        av1_fn_0025c760((u16)av1_fn_00254670(), &r0, &r1, &r2, &r3, &r4);
        pR(r0, 0x6);
        pR(r1, 0x14);
        pR(r2, 0x8);
        pR(0x80000000a4UL, 0x42);
        pR(0x156, 0);
        pR((u32)(xs << 4) | ((u64)(u32)(ys << 4) << 16), 5);
        pR(0, 3);
        pR((u32)((xs + (s32)((f32)((Scr *)av1_g_003e5700)->w * sc)) << 4)
           | ((u64)(u32)((ys + (s32)((f32)((Scr *)av1_g_003e5700)->h * sc)) << 4) << 16)
           | ((u64)((Gs *)av1_g_003e58b0)->z << 32), 5);
    }
    pR(((Gs *)av1_g_003e58b0)->q[1], 0x4c);
    pR(((Gs *)av1_g_003e58b0)->q[2], 0x4e);
    pR(((Gs *)av1_g_003e58b0)->q[0], 0x47);
    pR(((Gs *)av1_g_003e58b0)->q[5], 0x18);
    pR(((Gs *)av1_g_003e58b0)->q[3], 0x42);
    {
        if (((Zt *)av1_g_004371d4)->lock == 0) {
            u64 d;
            ((Zt *)av1_g_004371d4)->b = 1;
            d = 0x8000000044UL;
            ((Gs *)av1_g_003e58b0)->q[3] = d;
            pR(d, 0x42);
        }
    }
    av1_fn_003949b0();
    return id;
}
