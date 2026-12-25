#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 ctx, s32 idx);

/* Pops the next float argument of the script call and stores it in one lane of the object's vector. */
#define POP_LANE(lane, obj, ctx, idx) \
    { \
        f32 val = av1_fn_002be0f8(ctx, idx); \
        ps2_u128 vec = PS2_LQ(PS2_PTR((obj) + 0x40)); \
        PS2_VU0J_SETI_K(lane, vec, val); \
        PS2_SQ(PS2_PTR((obj) + 0x40), vec); \
    }

#define VTABLE(o) (*(s32 *)PS2_PTR((o) + 0x30))
#define VCALL(o, off) \
    PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(VTABLE(o) + (off) + 4))((o) + *(s16 *)PS2_PTR(VTABLE(o) + (off)))

/* Script command: pops z, y and x into the target object's vector, then runs two of its virtual updates. */
void func_00302D30(s32 ctx, s32 idx) {
    s32 obj = *(s32 *)PS2_PTR(ctx + 0xc8);

    POP_LANE(z, obj, ctx, idx)
    POP_LANE(y, obj, ctx, idx)
    POP_LANE(x, obj, ctx, idx)
    VCALL(obj, 0xa8);
    VCALL(obj, 0x90);
}
