#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 av1_g_003e5a78[];
extern u8 av1_g_004371c8[];
extern s32 av1_g_00428ad0;
extern s32 av1_g_00428ad4;
extern u8 av1_g_003e58b0[];
extern void av1_fn_003949b0(void);
extern void av1_fn_0024d890(void);
extern void av1_fn_002509a8(f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_002506e0(s32 a0);
extern void av1_fn_002507c0(f32 x, f32 y, f32 z);
extern void av1_fn_002506f0(void);
extern void av1_fn_0024ce68(void);

typedef struct { f32 x, y, z; } V3;
typedef struct { s32 w0; s32 w4; u8 b8; } St;
#define XN mn->x
#define XX ((f32 *)mn)[3]
#define V(a, b, c) av1_fn_002507c0(X##a, (b)->y, (c)->z)

static __inline__ void push(u64 a, u64 b) {
    u64 *q;
    s32 n;
    if (av1_g_00428ad0 == 0x20) {
        av1_fn_003949b0();
    }
    n = av1_g_00428ad0;
    q = (u64 *)PS2_PTR(n * 0x10 + av1_g_00428ad4);
    q[1] = b;
    q[0] = a;
    av1_g_00428ad0 = n + 1;
}

void func_00289BF0(s32 arg) {
    V3 *mn = (V3 *)PS2_PTR(arg);
    V3 *mx;
    St *st = (St *)av1_g_004371c8;
    St *st2;
    u8 *col = av1_g_003e5a78 + (((u32)arg >> 1) & 0x1c);
    f32 r = col[0] * 0.003921569f;
    f32 g = col[1] * 0.003921569f;
    f32 b = col[2] * 0.003921569f;
    f32 s;
    s32 i;
    s32 mode;

    if (st->b8 == 0) {
        st->w4 = 2;
    }
    st2 = (St *)((u8 *)st + 0x30);
    if (st2->b8 == 0 && (st2->w0 != 0 || st2->w4 != 0)) {
        u64 v;
        u8 *e = av1_g_003e58b0;
        st2->w4 = 0;
        st2->w0 = 0;
        v = *(u64 *)(e + 0x10) | 0x100000000ULL;
        *(s16 *)(e + 0x66) = 0;
        *(u64 *)(e + 0x10) = v;
        push(v, 0x4e);
    }
    s = 0.75f;
    i = 0;
    av1_fn_0024d890();
    mx = mn + 1;
    do {
        mode = 2;
        if (i == 0) {
            mode = 5;
            av1_fn_002509a8(r * s, g * s, b * s, 0.2f);
        } else {
            av1_fn_002509a8(r, g, b, 1.0f);
        }
        i++;
        av1_fn_002506e0(mode);
        V(N, mn, mn); V(X, mn, mn); V(X, mn, mx); V(N, mn, mx);
        av1_fn_002506f0();
        av1_fn_002506e0(mode);
        V(N, mx, mn); V(X, mx, mn); V(X, mx, mx); V(N, mx, mx);
        av1_fn_002506f0();
        av1_fn_002506e0(mode);
        V(N, mn, mn); V(X, mn, mn); V(X, mx, mn); V(N, mx, mn);
        av1_fn_002506f0();
        av1_fn_002506e0(mode);
        V(N, mn, mx); V(X, mn, mx); V(X, mx, mx); V(N, mx, mx);
        av1_fn_002506f0();
        av1_fn_002506e0(mode);
        V(N, mn, mn); V(N, mx, mn); V(N, mx, mx); V(N, mn, mx);
        av1_fn_002506f0();
        av1_fn_002506e0(mode);
        V(X, mn, mn); V(X, mx, mn); V(X, mx, mx); V(X, mn, mx);
        av1_fn_002506f0();
    } while (i < 2);
    av1_fn_0024ce68();
}
