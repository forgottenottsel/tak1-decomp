#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cef0(f32 x);

static inline u32 h2fexp(f32 f) {
    union {
        f32 f;
        u32 u;
    } c;
    c.f = f;
    return (c.u >> 23) & 0xff;
}

/* Nonzero when num / den would overflow or den's exponent is zero. */
static inline u8 h2divbad(f32 num, f32 den) {
    u32 e = h2fexp(den);
    if (e != 0) return !(h2fexp(num) < e + 0x7f);
    return 1;
}

static inline f32 h2sinh(f32 x) {
    return (av1_fn_0037cef0(x) - av1_fn_0037cef0(-x)) * 0.5f;
}

s32 func_00324910(s32 o, s32 out, f32 s) {
    f32 a;
    if (h2divbad(*(f32 *)PS2_PTR(o + 8), s)) return 0;
    a = *(f32 *)PS2_PTR(o + 8) / s;
    *(f32 *)PS2_PTR(out) =
        s * (h2sinh(a + *(f32 *)PS2_PTR(o + 0xc)) + h2sinh(a - *(f32 *)PS2_PTR(o + 0xc))) - *(f32 *)PS2_PTR(o + 4);
    return 1;
}
