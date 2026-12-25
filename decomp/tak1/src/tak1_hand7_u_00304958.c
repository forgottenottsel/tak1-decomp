#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32, s32);
extern f32 av1_fn_002be0f8(s32, s32);
extern void av1_fn_0032a5e0(s32, void *, f32, f32, s32);

#define POP_INT() av1_fn_002be098(self, stack)
#define POP_FLOAT() av1_fn_002be0f8(self, stack)

/* Script command: pop a flag, a duration and a vector (z, y, x), then start moving the object's vector towards it. */
void func_00304958(s32 self, s32 stack) {
    ps2_u128 target;
    s32 mover;
    f32 x;
    s32 on = POP_INT() != 0;
    f32 duration = POP_FLOAT();
#if !defined(__mips__)
    target = PS2_U128_ZERO;
#endif
    PS2_VU0J_SETI_K(z, target, POP_FLOAT());
    PS2_VU0J_SETI_K(y, target, POP_FLOAT());
    x = POP_FLOAT();
    mover = *(s32 *)PS2_PTR(self + 0xc8);
    PS2_VU0J_SETI_K(x, target, x);
    av1_fn_0032a5e0(mover, &target, duration, 0.0f, on);
}
