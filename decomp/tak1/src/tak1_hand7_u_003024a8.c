#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern f32 av1_fn_002be0f8(s32 ctx, s32 idx);
extern s32 av1_fn_0028e648(s32 a0);
extern s32 av1_fn_00254738(s32 a0);
extern void av1_fn_00252ed8(s32 a0);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

/* The object's motion block, created on first use. */
static __inline__ s32 motion_of(s32 obj) {
    if (S32_AT(S32_AT(obj, 0xa4), 0x90) == 0) {
        s32 src = S32_AT(av1_fn_0028e648(S32_AT(obj, 0xa4)), 0x64);
        s32 owner = S32_AT(obj, 0xa4);
        S32_AT(owner, 0x90) = av1_fn_00254738(src);
    }
    return S32_AT(S32_AT(obj, 0xa4), 0x90);
}

static __inline__ void set_field(s32 m, s32 off, f32 v) {
    *(f32 *)PS2_PTR(m + off) = v;
    av1_fn_00252ed8(m);
}

/* Script command: pops two floats and stores them in the target's motion block (+0x28, +0x24). */
void func_003024A8(s32 self, s32 idx) {
    f32 second = av1_fn_002be0f8(self, idx);
    f32 first = av1_fn_002be0f8(self, idx);
    s32 obj = S32_AT(self, 0xc8);
    set_field(motion_of(obj), 0x24, first);
    set_field(S32_AT(S32_AT(obj, 0xa4), 0x90), 0x28, second);
}
