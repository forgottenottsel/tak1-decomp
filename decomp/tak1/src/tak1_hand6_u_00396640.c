#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00394cb8(u32 v);
extern u8 av1_g_0043727c[];
extern u8 av1_g_00437288[];
extern u8 av1_g_004371f8[];
extern u8 av1_g_004372c4[];
extern u8 av1_g_004372ac[];
extern u8 av1_g_004410f8[];
extern u8 av1_g_003e58b0[];
extern s32 av1_g_00428ad0;
extern s32 av1_g_00428ad4;
extern void av1_fn_003949b0(void);
extern void av1_fn_00256e10(void *a0);
extern void av1_fn_00220980(s32 a0);
extern void av1_fn_00220ae0(s32 a0);
extern void av1_fn_00395818(s32 a0, void *a1, s32 a2);
extern u8 av1_g_70002080[];
extern s32 av1_g_00440f30[];
extern u8 *av1_g_00429a54;

typedef struct { ps2_u128 q[4]; } QW4;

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

static __inline__ s32 gst(void) {
    return av1_g_00440f30[0x34 / 4];
}

void func_00396640(u8 *a0, void *a1, u8 *a2, u8 *a3) {
    u32 fl;
    s32 o;
    u64 d;
    av1_fn_00394cb8(1);
    {
        u8 *t = av1_g_0043727c;
        s32 k = 1;
        if (t[8] == 0 && (*(s32 *)t != 0 || *(s32 *)(t + 4) != k)) {
            d = *(u64 *)av1_g_003e58b0 | 1;
            *(s32 *)(t + 4) = k;
            *(s32 *)t = 0;
            *(u64 *)av1_g_003e58b0 = d;
            pD(d, 0x47);
        }
    }
    {
        u8 *t = av1_g_00437288;
        s32 k = 1;
        if (t[8] == 0 && (*(s32 *)t != 0 || *(s32 *)(t + 4) != k)) {
            d = (*(u64 *)av1_g_003e58b0 & ~0xeUL) | 2;
            *(s32 *)(t + 4) = k;
            *(s32 *)t = 0;
            *(u64 *)av1_g_003e58b0 = d;
            pD(d, 0x47);
        }
    }
    {
        s32 one = 1;
        d = (*(u64 *)av1_g_003e58b0 & ~0x60000UL) | 0x20000;
        *(u16 *)(av1_g_003e58b0 + 0x64) = one;
        *(u64 *)av1_g_003e58b0 = d;
    }
    pR(d, 0x47);
    {
        u8 *t = av1_g_004371f8;
        if (t[8] == 0 && (*(s32 *)t != 0 || *(s32 *)(t + 4) != 0)) {
            u8 *s = av1_g_003e58b0;
            *(s32 *)(t + 4) = 0;
            *(s32 *)t = 0;
            d = *(u64 *)(s + 0x10) | 0x100000000UL;
            *(s16 *)(s + 0x66) = 0;
            *(u64 *)(s + 0x10) = d;
            pD(d, 0x4e);
        }
    }
    {
        u8 *t = av1_g_004372c4;
        if (t[8] == 0 && (*(s32 *)t != 0 || *(s32 *)(t + 4) != 0)) {
            *(s32 *)(t + 4) = 0;
            *(s32 *)t = 0;
        }
    }
    {
        u8 *t = av1_g_004372ac;
        if (t[8] == 0) *(s32 *)(t + 4) = 0xb;
    }
    av1_fn_00256e10(a1);
    fl = 0x100800;
    if (*(s32 *)a2 == 0) a2 = a0 + 0x68;
    o = *(s32 *)a2;
    if ((*(u16 *)(a0 + 2) & 0x40) && *(s32 *)PS2_PTR(o + 0x28) != *(s32 *)av1_g_70002080) {
        s32 stride;
        s32 cur;
        u8 *src;
        u8 *dst;
        u32 i;
        av1_fn_00220980(0xc);
        {
            s32 sm = 0x40;
            stride = 0x90;
            if ((*(s32 *)PS2_PTR(o + 0x1c) & 1) == 0) stride = sm;
        }
        cur = *(s32 *)av1_g_70002080;
        src = (u8 *)PS2_PTR(*(s32 *)(a3 + 0xc));
        if (cur != *(s32 *)PS2_PTR(o + 0x28)) {
            *(s32 *)PS2_PTR(o + 0x28) = cur;
            *(u8 *)PS2_PTR(o + 0x40) = 0;
            if (*(s32 *)PS2_PTR(o + 0x2c) == *(s32 *)PS2_PTR(o + 0x30)) {
                *(s32 *)PS2_PTR(o + 0x2c) = *(s32 *)PS2_PTR(o + 0x34);
                *(s32 *)PS2_PTR(o + 0x14) = *(s32 *)PS2_PTR(o + 0x3c);
            } else {
                *(s32 *)PS2_PTR(o + 0x2c) = *(s32 *)PS2_PTR(o + 0x30);
                *(s32 *)PS2_PTR(o + 0x14) = *(s32 *)PS2_PTR(o + 0x38);
            }
        }
        dst = (u8 *)PS2_PTR(*(s32 *)PS2_PTR(o + 0x2c));
        i = 0;
        while (i < *(u16 *)a3) {
            i++;
            *(QW4 *)dst = *(QW4 *)src;
            src += 0xe0;
            dst += stride;
        }
        av1_fn_00220ae0(0xc);
    }
    if (av1_g_004410f8[7] != 0) {
        pR(0x7880f, 0x47);
        fl |= 0x80;
        fl &= ~0x40U;
        pR(0xa, 0x42);
    }
    pR(0x80000000a8UL, 0x42);
    av1_fn_003949b0();
    av1_fn_00220980(0xb);
    av1_fn_00395818(o, a1, fl);
    av1_fn_00220ae0(0xb);
    if (av1_g_004410f8[7] != 0) {
        pD(*(u64 *)av1_g_003e58b0, 0x47);
        pR(*(u64 *)(av1_g_003e58b0 + 0x18), 0x42);
    }
    if (gst() != 0) {
        *(s32 *)PS2_PTR(gst() + 0x91c) += *(s32 *)(a0 + 0x70);
        if (gst() != 0) {
            u8 *fp = av1_g_00429a54;
            *(s32 *)PS2_PTR(gst() + 0x924) += *(s32 *)(a0 + 0x70) - *(s32 *)(a0 + 0x74) * 2;
            if (*(fp + 1) & 4) {
                *(s32 *)PS2_PTR(gst() + 0x928) += *(s32 *)(a0 + 0x70) - *(s32 *)(a0 + 0x74) * 2;
            } else {
                *(s32 *)PS2_PTR(gst() + 0x92c) += *(s32 *)(a0 + 0x70) - *(s32 *)(a0 + 0x74) * 2;
            }
            if (gst() != 0) {
                *(s32 *)PS2_PTR(gst() + 0x934) += *(s32 *)(a0 + 0x70) - *(s32 *)(a0 + 0x74) * 2;
            }
        }
    }
    if (a3 != 0 && gst() != 0) {
        *(s32 *)PS2_PTR(gst() + 0x96c) += *(u16 *)a3;
    }
}
