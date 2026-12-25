#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 ctx, s32 idx);

#define W_3060c8(p, o) (*(s32 *)PS2_PTR((p) + (o)))

/* Pops z, y and x from a script stack and hands the vector to the owner's virtual setter with time 0. */
void func_003060C8(s32 self, s32 idx) {
    ps2_u128 v[1];
    ps2_u128 t;
    f32 c = av1_fn_002be0f8(self, idx);
    s32 obj;
    s32 vt;

#if !defined(__mips__)
    v[0] = PS2_U128_ZERO;
#endif
    t = PS2_LQ(v);
    PS2_VU0J_SETI_K(z, t, c);
    PS2_SQ(v, t);
    c = av1_fn_002be0f8(self, idx);
    t = PS2_LQ(v);
    PS2_VU0J_SETI_K(y, t, c);
    PS2_SQ(v, t);
    c = av1_fn_002be0f8(self, idx);
    t = PS2_LQ(v);
    obj = W_3060c8(self, 0xc8);
    PS2_VU0J_SETI_K(x, t, c);
    PS2_SQ(v, t);
    vt = W_3060c8(obj, 0x30);
    PS2_CALLFN(void, (s32, s32, f32), W_3060c8(vt, 0x1c4))(obj + *(s16 *)PS2_PTR(vt + 0x1c0), PS2_ADDR(v), 0.0f);
}
