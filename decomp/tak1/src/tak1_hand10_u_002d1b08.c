#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042ce00; /* the result, a quad */
extern s32 av1_gp_0042ce10; /* set once the result exists */

typedef struct {
    u8 pad_00[0x10];
    ps2_u128 start;
    ps2_u128 velocity;
    f32 gravity;        /* 0x30 */
} Throw;

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_VU0J_QMFC2(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 f) {
    ps2_u128 s;
    ps2_u128 r;
    PS2_VU0J_QMTC2(s, f);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, s);
    return r;
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

/* v.y + f */
static __inline__ f32 y_plus(ps2_u128 v, f32 f) {
    ps2_u128 y;
    f32 r;
    PS2_VU0J_QMTC2(y, f);
    PS2_VU0J_VBCK(add, y, x, y, y, v);
    PS2_VU0J_QMFC2(r, y);
    return r;
}

/* Where a thrown object is after a time. Returns the address of the one shared result. */
s32 func_002D1B08(const Throw *self, f32 time) {
    ps2_u128 *result;
    ps2_u128 p;
    f32 drop;

    if (av1_gp_0042ce10 == 0) {
        av1_gp_0042ce10 = 1;
    }
    result = (ps2_u128 *)PS2_PTR(PS2_ADDR(&av1_gp_0042ce00));
    drop = self->gravity * time * time * 0.5f;
    p = vec_add(self->start, vec_scale(self->velocity, time));
    *result = vec_make(vec_x(p), y_plus(p, drop), vec_z(p));
    return PS2_ADDR(result);
}
