#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_gp_00428a10;
extern void av1_fn_002555b0(void);
extern void av1_fn_00255ba8(u32 val);
extern u8 av1_g_003e5700[];
extern void av1_fn_002564b8(s32 a0, s32 a1, s32 a2, u8 a3, s32 a4, u8 a5);
extern void av1_fn_00255c48(s32 a0, s32 a1, s32 a2, u8 a3);
extern void av1_fn_00255c40(u32 val);
extern s32 av1_g_00428ad0;
extern void av1_fn_003949b0(void);
extern s32 av1_g_00428ad4;
extern void av1_fn_00255e00(s32 a0, s32 a1, s32 a2, u8 a3, s32 a4);
extern void av1_fn_00256820(s32 a0, s32 a1, s32 a2, u8 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 s0, s32 s1, s32 s2);
extern u8 av1_gp_00428a0c;
extern s32 av1_gp_00428a04;
extern s32 av1_fn_002561a8(s32 a0, s32 a1, s32 a2, s32 a3, u8 a4, s32 a5, s32 a6, f32 f);
extern s32 av1_gp_00428a08;
extern u8 av1_gp_00428a12;
extern u8 av1_gp_00428a11;
extern void av1_fn_00255bb0(u8 a0, u8 a1, u8 a2, u8 a3);
extern void av1_fn_00255b38(void);
extern void av1_fn_00255880(void);
extern void av1_fn_00223300(void);
extern u32 av1_fn_00223578(void);
extern u32 av1_fn_00223580(void);
extern u32 av1_fn_00223570(void);
extern u32 av1_gp_00428a14;
extern u8 av1_g_00441020[];
extern void av1_fn_00220980(s32 a0);
extern void av1_fn_0024e188(void);
extern void av1_fn_00220ae0(u32 a0);

typedef union { u32 v; ps2_u128 q; } U4;

static inline u8 *BA(u8 *g) { return g; }

static inline void pR(u64 val, u64 reg) {
    s32 i;
    s32 pk;
    if (av1_g_00428ad0 == 32) av1_fn_003949b0();
    i = av1_g_00428ad0;
    pk = (i << 4) + av1_g_00428ad4;
    *(u64 *)PS2_PTR(pk + 8) = reg;
    *(u64 *)PS2_PTR(pk) = val;
    av1_g_00428ad0 = i + 1;
}

static __inline__ void pR2(u64 val, u64 reg) {
    s32 i;
    s32 pk;
    if (av1_g_00428ad0 == 32) av1_fn_003949b0();
    i = av1_g_00428ad0;
    pk = (i << 4) + av1_g_00428ad4;
    *(u64 *)PS2_PTR(pk + 8) = reg;
    *(u64 *)PS2_PTR(pk) = val;
    av1_g_00428ad0 = i + 1;
}

s32 func_0024E1D8(void) {
    u32 c0, a, b, c, d, e;
    U4 u;
    if (av1_gp_00428a10 != 0) {
        s32 h;
        av1_fn_002555b0();
        av1_fn_00255ba8(0x3fff);
        av1_fn_002564b8(*(s32 *)(BA(av1_g_003e5700) + 0x5c), *(s32 *)(BA(av1_g_003e5700) + 0), *(s32 *)(BA(av1_g_003e5700) + 4), *(u8 *)(BA(av1_g_003e5700) + 0x80), *(s32 *)(BA(av1_g_003e5700) + 0x54), *(u8 *)(BA(av1_g_003e5700) + 0x7c));
        av1_fn_00255ba8(0);
        av1_fn_00255c48(*(s32 *)(BA(av1_g_003e5700) + 0x5c), *(s32 *)(BA(av1_g_003e5700) + 0), *(s32 *)(BA(av1_g_003e5700) + 4), *(u8 *)(BA(av1_g_003e5700) + 0x80));
        av1_fn_00255ba8(0xffffff);
        av1_fn_00255c40(0x8000ff);
        pR(0x70000, 0x47);
        av1_fn_00255e00(*(s32 *)(BA(av1_g_003e5700) + 0x54), *(s32 *)(BA(av1_g_003e5700) + 0), *(s32 *)(BA(av1_g_003e5700) + 4), *(u8 *)(BA(av1_g_003e5700) + 0x7c), 0);
        pR(0x30000, 0x47);
        av1_fn_00255ba8(0);
        av1_fn_00256820(*(s32 *)(BA(av1_g_003e5700) + 0x54), *(s32 *)(BA(av1_g_003e5700) + 0), *(s32 *)(BA(av1_g_003e5700) + 4), *(u8 *)(BA(av1_g_003e5700) + 0x7c), *(s32 *)(BA(av1_g_003e5700) + 0x5c), *(s32 *)(BA(av1_g_003e5700) + 0), *(s32 *)(BA(av1_g_003e5700) + 4), 0, 0, 8, 8);
        pR(0x60, 0x14);
        av1_fn_00255ba8(0);
        h = av1_fn_002561a8(*(s32 *)(BA(av1_g_003e5700) + 0x5c), *(s32 *)(BA(av1_g_003e5700) + 0), *(s32 *)(BA(av1_g_003e5700) + 4), 0, av1_gp_00428a0c, av1_gp_00428a04, av1_gp_00428a08, 0.5f);
        if (av1_gp_00428a12 != 0) pR2(0x80000000a8UL, 0x42);
        else pR2(0x8000000011UL, 0x42);
        if (av1_gp_00428a11 != 0) av1_fn_00255bb0(0x80, 0, 0, 0x80);
        av1_fn_00256820(h, *(s32 *)(BA(av1_g_003e5700) + 0) >> 1, *(s32 *)(BA(av1_g_003e5700) + 4) >> 1, 0, *(s32 *)(BA(av1_g_003e5700) + 0x54), *(s32 *)(BA(av1_g_003e5700) + 0), *(s32 *)(BA(av1_g_003e5700) + 4), *(u8 *)(BA(av1_g_003e5700) + 0x7c), 1, 8, 8);
        av1_fn_00255bb0(0x80, 0x80, 0x80, 0x80);
        pR2(0x8000000044UL, 0x42);
        pR(0, 0x14);
        av1_fn_00255b38();
        av1_fn_00255880();
    }
    av1_fn_00223300();
    PS2_EE_MFC0_COUNT(c0);
    a = av1_fn_00223578();
    b = av1_fn_00223580();
    c = av1_fn_00223570();
    d = c0 - av1_gp_00428a14 - a;
    *(u32 *)(BA(av1_g_00441020) + 0x64) = d / 295;
    *(u32 *)(BA(av1_g_00441020) + 0x6c) = b / 295;
    *(u32 *)(BA(av1_g_00441020) + 0x60) = c / 295;
    *(u32 *)(BA(av1_g_00441020) + 0x68) = a / 295;
    av1_fn_00220980(2);
    av1_fn_0024e188();
    av1_fn_00220ae0(2);
    PS2_EE_MFC0_COUNT(e);
    u.v = e;
    av1_gp_00428a14 = e;
    (void)u;
    return 1;
}
