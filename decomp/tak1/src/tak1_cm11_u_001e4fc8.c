#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_001e71c8(s32 a0);
extern s32 av1_fn_0020e540(s32 a0);
extern void av1_fn_001f4060(s32 a0, s32 a1);
extern void av1_fn_001e3e20(s32 a0);
extern s32 av1_gp_00421628;
extern s32 av1_fn_001b9470(s32 a0, s32 a1);
extern f32 av1_g_0043f9c0[];
extern void av1_fn_001e32c0(s32 a0, s32 a1);
typedef struct { u8 v; } B1;
static __inline__ s32 same(f32 a, f32 b) {
    s32 r = 1;
    if (!(__builtin_fabsf(a - b) < 1e-07f)) r = 0;
    return r;
}
static __inline__ s32 z(s32 v) { return v == 0; }
static __inline__ u8 idle(s32 q) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(q + 0xfec) != 0) r.v = z(*(u8 *)PS2_PTR(q + 0x1030));
    return r.v;
}

void func_001E4FC8(s32 a0) {
    B1 r;
    s32 w;
    s32 q;
    r.v = 0;
    av1_fn_001e71c8(*(s32 *)PS2_PTR(a0 + 0x9c));
    w = *(s32 *)PS2_PTR(a0);
    {
        s32 d = *(s32 *)PS2_PTR(av1_fn_0020e540(w) + 0xd8);
        s32 t = 1;
        if (d != 0) {
            if (!(__builtin_fabsf(*(f32 *)PS2_PTR(w + 0x298) - *(f32 *)PS2_PTR(w + 0x29c)) < 1e-07f)) t = 0;
            if (t) r.v = 1;
        }
    }
    q = *(s32 *)PS2_PTR(a0 + 0x9c);
    if (r.v) av1_fn_001f4060(q + 0xe8, q + 0x1c8);
    else av1_fn_001f4060(q + 0xe8, q + 0xf0);
    av1_fn_001e3e20(a0);
    if (*(u8 *)PS2_PTR(av1_gp_00421628 + 0xc0) != 0 && av1_fn_001b9470(*(s32 *)PS2_PTR(a0), 10) != 0) {
        q = *(s32 *)PS2_PTR(a0 + 0x9c);
        av1_fn_001f4060(q + 0xe8, q + 0x1c8);
    }
    if (idle(*(s32 *)PS2_PTR(a0 + 0x9c))) {
        s32 q4 = *(s32 *)PS2_PTR(a0 + 0x9c);
        *(u8 *)PS2_PTR(a0 + 0x1e3) = 0;
        if (*(u8 *)PS2_PTR(q4 + 0x10c1) != 0) {
            if (av1_g_0043f9c0[0] <= *(f32 *)PS2_PTR(a0 + 0x1c0) + *(f32 *)PS2_PTR(q4 + 0x2c4))
                *(s32 *)PS2_PTR(a0 + 0x1c4) = 2;
        } else {
            s32 c = *(s32 *)PS2_PTR(a0 + 0x1c4);
            if (c >= 0) {
                c--;
                *(s32 *)PS2_PTR(a0 + 0x1c4) = c;
                if (c < 0) av1_fn_001e32c0(a0, 0);
            }
        }
    }
}
