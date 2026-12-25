#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern f32 av1_fn_002be0f8(s32 a0, s32 a1);

/* Script op: calls an actor's virtual method with a point (read as z, y, x) and a number. */
void func_00306178(s32 a0, s32 a1) {
    ps2_u128 p;
    s32 actor = av1_fn_002be098(a0, a1);
    f32 t = av1_fn_002be0f8(a0, a1);
    f32 f;
    s32 vt;
#if !defined(__mips__)
    p = PS2_U128_ZERO;
#endif
    f = av1_fn_002be0f8(a0, a1);
    { ps2_u128 v = p; PS2_VU0J_SETI_K(z, v, f); p = v; }
    f = av1_fn_002be0f8(a0, a1);
    { ps2_u128 v = p; PS2_VU0J_SETI_K(y, v, f); p = v; }
    f = av1_fn_002be0f8(a0, a1);
    { ps2_u128 v = p; PS2_VU0J_SETI_K(x, v, f); p = v; }
    vt = *(s32 *)PS2_PTR(actor + 48) + 448;
    PS2_CALLFN(void, (s32, s32, f32), *(s32 *)PS2_PTR(vt + 4))(actor + *(s16 *)PS2_PTR(vt), PS2_ADDR(&p), t);
}
