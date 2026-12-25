#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 script, s32 args);
extern s32 av1_fn_00226b80(s32 list, s32 type);
extern s32 av1_fn_001ac9a0(s32 obj, s32 out, s32 mode, f32 t);
extern s32 av1_g_0042820c;

/* Script command: reads x, y, z and stores them as the position of a new type-10 object. */
void func_0016CBA0(s32 script, s32 args) {
    struct { ps2_u128 result, unset, x, xy, xyz; } v;
    ps2_u128 pos;
    s32 obj;
    f32 f;

#if !defined(__mips__)
    v.unset = PS2_U128_ZERO; /* retail starts from an uninitialised vector */
#endif
    f = av1_fn_002be0f8(script, args);
    pos = v.unset;
    PS2_VU0J_SETI_K(x, pos, f);
    v.x = pos;
    f = av1_fn_002be0f8(script, args);
    pos = v.x;
    PS2_VU0J_SETI_K(y, pos, f);
    v.xy = pos;
    f = av1_fn_002be0f8(script, args);
    pos = v.xy;
    PS2_VU0J_SETI_K(z, pos, f);
    v.xyz = pos;
    obj = av1_fn_00226b80(av1_g_0042820c + 0x74, 10);
    *(ps2_u128 *)PS2_PTR(obj + 0x40) = v.xyz;
    av1_fn_001ac9a0(obj, PS2_ADDR(&v.result), 1, 0.0f);
}
