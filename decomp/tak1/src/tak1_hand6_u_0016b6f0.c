#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern s32 av1_fn_0018e410(s32 obj, s32 name, ps2_u128 pos);
extern void av1_fn_0018ee88(s32 obj, s32 on);
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0021d348(s32 p);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 obj);
extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern s32 av1_fn_002be150(s32 a0, s32 a1, void *owned);

/* Script op: spawn(on, inherit, name, x, y, z): constructs a 1744-byte object at the given position. */
void func_0016B6F0(s32 a0, s32 a1) {
    u8 owned[16];
    ps2_u128 s[4];
    ps2_u128 v;
    s32 on;
    s32 inherit;
    s32 name;
    s32 obj;
    s32 vt;
    f32 f;
#if !defined(__mips__)
    s[0] = PS2_U128_ZERO;
#endif
    on = av1_fn_002be098(a0, a1);
    inherit = av1_fn_002be098(a0, a1);
    name = av1_fn_002be150(a0, a1, owned);
    f = av1_fn_002be0f8(a0, a1);
    v = s[0]; PS2_VU0J_SETI_K(z, v, f); s[1] = v;
    f = av1_fn_002be0f8(a0, a1);
    v = s[1]; PS2_VU0J_SETI_K(y, v, f); s[2] = v;
    f = av1_fn_002be0f8(a0, a1);
    v = s[2]; PS2_VU0J_SETI_K(x, v, f); s[3] = v;
    obj = av1_fn_0018e410(av1_fn_0021d158(1744), name, s[3]);
    av1_fn_0018ee88(obj, on != 0);
    vt = *(s32 *)PS2_PTR(obj + 48);
    PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 372))(obj + *(s16 *)PS2_PTR(vt + 368));
    if (inherit != 0) *(s32 *)PS2_PTR(obj + 1616) = *(s32 *)PS2_PTR(a0 + 200);
    av1_fn_002bdf98(a0, a1, obj);
    if (owned[0] && name != 0) av1_fn_0021d348(name);
}
