#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern s32 av1_fn_0018dfb0(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, f32 f12);
extern void av1_fn_0021d348(s32 a0);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_002be150(s32 a0, s32 a1, s32 a2);
extern s32 av1_g_0042c820;
extern s32 av1_g_0042c824;

typedef struct {
    u8 own[16];
    ps2_u128 v;
} H2L17e618;

void func_0017E618(s32 a0, s32 a1) {
    H2L17e618 L;
    ps2_u128 v;
    s32 x, y, z, t, p, r;
    f32 f;
    x = av1_fn_002be150(a0, a1, PS2_ADDR(&L.own[0]));
    y = av1_fn_002be150(a0, a1, PS2_ADDR(&L.own[1]));
    z = av1_fn_002be150(a0, a1, PS2_ADDR(&L.own[2]));
#if !defined(__mips__)
    L.v = PS2_U128_ZERO;
#endif
    f = av1_fn_002be0f8(a0, a1);
    v = L.v;
    PS2_VU0J_SETI_K(x, v, f);
    L.v = v;
    f = av1_fn_002be0f8(a0, a1);
    v = L.v;
    PS2_VU0J_SETI_K(y, v, f);
    L.v = v;
    f = av1_fn_002be0f8(a0, a1);
    v = L.v;
    PS2_VU0J_SETI_K(z, v, f);
    L.v = v;
    f = av1_fn_002be0f8(a0, a1);
    t = -1;
    p = *(s32 *)PS2_PTR(a0 + 0xc8);
    if (p != 0 && (*(s32 *)PS2_PTR(p) & av1_g_0042c824) == av1_g_0042c820) t = *(s32 *)PS2_PTR(p + 0x498);
    r = av1_fn_0018dfb0(x, y, z, PS2_ADDR(&L.v), t, f);
    if (L.own[0] && x) av1_fn_0021d348(x);
    if (L.own[1] && y) av1_fn_0021d348(y);
    if (L.own[2] && z) av1_fn_0021d348(z);
    av1_fn_002bdf98(a0, a1, r);
}
