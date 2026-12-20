#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern f32 av1_fn_0037cdc8(f32, f32);
extern f32 av1_gp_0042b840;
extern f32 av1_gp_0042b844;
extern void av1_fn_001c2a50(s32, void *, void *);
extern f32 av1_fn_001c2b28(f32, f32);
extern f32 av1_fn_001c2b08(f32, f32);
extern void av1_fn_001e05a8(void *);
static __inline__ f32 wrap_(f32 a) {
    if (a > 1000.0f || a < -1000.0f) {
        a = 0.0f;
    }
    while (a < -av1_gp_0042b840) {
        a += av1_gp_0042b844;
    }
    while (a > av1_gp_0042b840) {
        a -= av1_gp_0042b844;
    }
    return a;
}
void func_001DD8E8(u8 *a0, f32 x, f32 y) {
    f32 a;
    f32 d;
    f32 t;
    f32 s;
    f32 lim;
    u8 *o;
    s32 obj;
    s32 vt;
    s32 r;
    if (*(s16 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)a0 + 0xa4) + 0xf0) + 0xa) != 0x901) return;
    o = (u8 *)PS2_PTR(*(s32 *)PS2_PTR(*(s32 *)a0 + 0x3e3c));
    obj = *(s32 *)(o + 0x84);
    r = 0;
    if (obj != 0) {
        vt = *(s32 *)PS2_PTR(obj + 0xc);
        r = PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(vt + 0x2c))(obj + *(s16 *)PS2_PTR(vt + 0x28));
    }
    if (r == 1 || r == 6 || r == 9 || r == 10 || r == 17 || r == 13) {
        a = wrap_(av1_fn_0037cdc8(-*(f32 *)(o + 0x68), -*(f32 *)(o + 0x70)));
    } else {
        a = 0.0f;
    }
    av1_fn_001c2a50(*(s32 *)PS2_PTR(*(s32 *)a0 + 0x330), &x, &y);
    d = av1_fn_001c2b28(x, y);
    t = av1_fn_001c2b08(x, y) + a - *(f32 *)PS2_PTR(*(s32 *)a0 + 0x384);
    lim = -0.5f;
    PS2_VU0_QMTC2(vf1, t);
    PS2_VU0_VCALLMS(0xb0);
    PS2_VU0_QMFC2_I(s, vf2);
    if (d * s < lim) {
        av1_fn_001e05a8(a0);
    }
}
