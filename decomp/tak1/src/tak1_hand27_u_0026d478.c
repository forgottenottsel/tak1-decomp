#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;
} Object;

typedef struct {
    s32 object;  /* 0x00, Object */
    s32 nearest; /* 0x04, -1 to choose by distance */
} Member;

static __inline__ ps2_u128 vec_one(void) { ps2_u128 v; PS2_VU0J_ONE(v); return v; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_V3(sub, xyzw, d, a, b); return d; }

static __inline__ f32 length_squared(ps2_u128 v) {
    ps2_u128 one, squares, out;
    f32 length;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(out, one, acc, squares);
    PS2_VU0J_QMFC2(length, out);
    return length;
}

/* Which of the two viewpoints the member is nearer to. */
s32 func_0026D478(void *self, Member *member, const ps2_u128 *points, const ps2_u128 *directions, s32 count) {
    (void)self;
    (void)directions;
    if (count == 1) return 0;
    if (member->nearest >= 0) return member->nearest;
    {
        ps2_u128 position = ((const Object *)PS2_PTR(member->object))->position;
        if (length_squared(vec_sub(points[0], position)) < length_squared(vec_sub(points[1], position))) return 0;
        return 1;
    }
}
