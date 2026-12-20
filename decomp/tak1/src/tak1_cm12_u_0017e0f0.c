#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_0042a8fc;
extern s32 av1_gp_00421f38;
extern s32 av1_g_0043f9dc[];
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);
typedef struct { u8 v; } B1;
static __inline__ s32 eq1(s32 v) { return v == 1; }
static __inline__ u8 ok(s32 p, s32 i) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + i) == 0) r.v = eq1(*(u8 *)PS2_PTR(p + i + 1));
    return r.v;
}

static __inline__ s32 keep(s32 r, s32 g, s32 x) { if (g == 0) r = 0; if (x == 1) r = 0; return r; }
void func_0017E0F0(s32 a0, s32 a1) {
    s32 o = av1_g_0042a8fc;
    s32 vt = *(s32 *)PS2_PTR(o);
    s32 p = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 0x2c))(o + *(s16 *)PS2_PTR(vt + 0x28), 0);
    s32 r = 0;
    if (ok(p, 0xc) || ok(p, 0xe) || ok(p, 0x10) || ok(p, 0xa)) r = 1;
    r = keep(r, av1_g_0043f9dc[0], *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_gp_00421f38 + 0x21c) + 4));
    av1_fn_002bdf98(a0, a1, r);
}
