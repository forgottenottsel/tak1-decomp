#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 ctx, s32 idx);
extern s32 av1_fn_002be098(s32 ctx, s32 idx);
extern void av1_fn_002bdfe0(s32 ctx, s32 idx, f32 value);

typedef struct {
    u8 pad00[0x20];
    s16 delta;  /* 0x20: this-pointer adjustment */
    s16 index;
    s32 method; /* 0x24: f32 (this, ps2_u128 pos) */
} VTable;

/* `*out` = `*in` with one lane replaced. */
#define DEFINE_WITH_LANE(lane)                                                                   \
    static __inline__ void with_##lane(ps2_u128 *out, const ps2_u128 *in, f32 value) {           \
        ps2_u128 v = *in;                                                                        \
        PS2_VU0J_SETI_K(lane, v, value);                                                         \
        *out = v;                                                                                \
    }
DEFINE_WITH_LANE(x)
DEFINE_WITH_LANE(y)
DEFINE_WITH_LANE(z)

/* Script call: reads a position (z, y, x) and an object, and returns the object's value at that position. */
void func_00305D18(s32 ctx, s32 idx) {
    ps2_u128 v[4];
    s32 obj;
    const VTable *vt;
#if !defined(__mips__)
    v[0] = PS2_U128_ZERO;
#endif
    with_z(&v[1], &v[0], av1_fn_002be0f8(ctx, idx));
    with_y(&v[2], &v[1], av1_fn_002be0f8(ctx, idx));
    with_x(&v[3], &v[2], av1_fn_002be0f8(ctx, idx));
    obj = av1_fn_002be098(ctx, idx);
    vt = (const VTable *)PS2_PTR(*(s32 *)PS2_PTR(obj + 0x14));
    av1_fn_002bdfe0(ctx, idx, PS2_CALLFN(f32, (s32, ps2_u128), vt->method)(obj + vt->delta, v[3]));
}
