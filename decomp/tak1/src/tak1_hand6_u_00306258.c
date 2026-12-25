#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 ctx, s32 idx);

#define W_306258(p, o) (*(s32 *)PS2_PTR((p) + (o)))

/* Reads four floats from a stream (w first, then z, y, x) and hands the vector to the owner. */
void func_00306258(s32 self, s32 idx) {
    ps2_u128 v[1];
    ps2_u128 t;
    f32 w = av1_fn_002be0f8(self, idx);
    f32 c;
    s32 obj;
    s32 vt;

#if !defined(__mips__)
    v[0] = PS2_U128_ZERO;
#endif
    c = av1_fn_002be0f8(self, idx);
    t = PS2_LQ(v);
    PS2_VU0J_SETI_K(z, t, c);
    PS2_SQ(v, t);
    c = av1_fn_002be0f8(self, idx);
    t = PS2_LQ(v);
    PS2_VU0J_SETI_K(y, t, c);
    PS2_SQ(v, t);
    c = av1_fn_002be0f8(self, idx);
    t = PS2_LQ(v);
    obj = W_306258(self, 0xc8);
    PS2_VU0J_SETI_K(x, t, c);
    PS2_SQ(v, t);
    vt = W_306258(obj, 0x30);
    PS2_CALLFN(void, (s32, s32, f32), W_306258(vt, 0x1c4))(obj + *(s16 *)PS2_PTR(vt + 0x1c0), PS2_ADDR(v), w);
}
