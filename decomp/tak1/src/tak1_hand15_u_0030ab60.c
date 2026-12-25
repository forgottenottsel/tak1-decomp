#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 thread, s32 stack);
extern void av1_fn_002bdfe0(s32 thread, s32 stack, f32 value);

static __inline__ f32 vu0_sin(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0x88, angle);
    return r;
}

/* Script operation: replaces the angle on the stack by its sine. */
void func_0030AB60(s32 thread, s32 stack) {
    av1_fn_002bdfe0(thread, stack, vu0_sin(av1_fn_002be0f8(thread, stack)));
}
