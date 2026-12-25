#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_0021d348(void *block);
extern void av1_fn_002a2f48(s32 name, const void *position, const void *direction, s32 a3, s32 a4, s32 a5, f32 delay,
                            f32 volume, f32 pitch, f32 range, s32 a6, s32 owner, s32 a8);
extern f32 av1_fn_002be0f8(void *self, s32 stack);
extern s32 av1_fn_002be150(void *self, s32 stack, u8 *must_free);
}

typedef struct {
    ps2_u128 q;
} Vector;

typedef struct {
    f32 m[9];
} Matrix3;

typedef struct {
    u8 unk0[0x40];
    ps2_u128 position;
    Matrix3 rotation;
} Body;

typedef struct {
    u8 unk0[0xc8];
    s32 body;
} Actor;

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 rotate(const Matrix3 *by, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * by->m[0] + y * by->m[3] + z * by->m[6], x * by->m[1] + y * by->m[4] + z * by->m[7],
                    x * by->m[2] + y * by->m[5] + z * by->m[8]);
}

static __inline__ void vec_add_to(Vector *to, ps2_u128 by) {
    ps2_u128 sum;
    PS2_VU0J_V3(add, xyzw, sum, to->q, by);
    to->q = sum;
}

static __inline__ bool is_zero(ps2_u128 v) { return lane_x(v) == 0.0f && lane_y(v) == 0.0f && lane_z(v) == 0.0f; }

static __inline__ void set_x(Vector *v, f32 to) { ps2_u128 q = v->q; PS2_VU0J_SETI_K(x, q, to); v->q = q; }
static __inline__ void set_y(Vector *v, f32 to) { ps2_u128 q = v->q; PS2_VU0J_SETI_K(y, q, to); v->q = q; }
static __inline__ void set_z(Vector *v, f32 to) { ps2_u128 q = v->q; PS2_VU0J_SETI_K(z, q, to); v->q = q; }

/* Script command: plays the named effect at a point, and in a direction if one is given, both in the actor's own space. */
extern "C" void func_00300328(Actor *self, s32 stack) {
    u8 must_free;
    Vector position;
    Vector direction;
    const Body *body;
    s32 name;

#if !defined(__mips__)
    direction.q = PS2_U128_ZERO;
    position.q = PS2_U128_ZERO;
#endif
    set_z(&direction, av1_fn_002be0f8(self, stack));
    set_y(&direction, av1_fn_002be0f8(self, stack));
    set_x(&direction, av1_fn_002be0f8(self, stack));
    set_z(&position, av1_fn_002be0f8(self, stack));
    set_y(&position, av1_fn_002be0f8(self, stack));
    set_x(&position, av1_fn_002be0f8(self, stack));
    name = av1_fn_002be150(self, stack, &must_free);
    body = (const Body *)PS2_PTR(self->body);
    position.q = rotate(&body->rotation, position.q);
    vec_add_to(&position, body->position);
    direction.q = rotate(&body->rotation, direction.q);
    if (is_zero(direction.q)) {
        av1_fn_002a2f48(name, &position, NULL, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    } else {
        av1_fn_002a2f48(name, &position, &direction, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    }
    if (must_free && name) av1_fn_0021d348(PS2_PTR(name));
}
