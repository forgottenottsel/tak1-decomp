#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[9]; } Matrix3;
typedef struct { u8 pad00[0x40]; ps2_u128 position; } Body;
typedef struct { u8 pad00[0xc8]; s32 body; } Thrower;
typedef struct { u8 pad000[0x1b4]; s32 target; } Entry; /* target: where the thing to hit is */

extern "C" {
extern u8 av1_g_0042cdf0[8]; /* random numbers */
extern f32 av1_g_0042b860;   /* pi / 180 */
extern f32 av1_fn_002be0f8(void *self, s32 index);
extern void *av1_fn_002be098(void *self, s32 index);
extern f32 av1_fn_002c5f90(f32 low, f32 high, void *random);
extern void av1_fn_001584a8(void *body, void *at, s32 a2, f32 speed);
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ Vec3 vec3_set(Vec3 *out, ps2_u128 v) { PS2_MMI_SW_W0(&out->x, v); out->y = lane_y(v); out->z = lane_z(v); return *out; }

/* Quadword read from an address of any alignment. */
static __inline__ ps2_u128 load_unaligned(const Vec3 *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, at);
    return v;
}

/* Sine and cosine from the VU0 program at 0xd0. */
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle);
}

static __inline__ const Matrix3 *rotation_y(Matrix3 *r, f32 angle) {
    f32 s, c;
    sine_cosine(angle, &s, &c);
    r->m[0] = c; r->m[1] = 0.0f; r->m[2] = -s;
    r->m[3] = 0.0f; r->m[4] = 1.0f; r->m[5] = 0.0f;
    r->m[6] = s; r->m[7] = 0.0f; r->m[8] = c;
    return r;
}

/* Vector turned by a matrix that only turns about y. */
static __inline__ ps2_u128 rotate(const Matrix3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4], x * m->m[2] + z * m->m[8]);
}

/* Throws at the chosen target, off by up to `spread` degrees, or straight ahead without one. */
extern "C" void func_00166958(Thrower *self, s32 index) {
    f32 spread = av1_fn_002be0f8(self, index);
    f32 speed = av1_fn_002be0f8(self, index);
    Entry *entry = (Entry *)av1_fn_002be098(self, index);
    Body *body = (Body *)PS2_PTR(self->body);
    if (entry != 0) {
        Vec3 at = *(const Vec3 *)PS2_PTR(entry->target);
        ps2_u128 offset = vec_sub(load_unaligned(&at), body->position);
        Matrix3 turn;
        rotation_y(&turn, av1_fn_002c5f90(-spread, spread, av1_g_0042cdf0) * av1_g_0042b860);
        vec3_set(&at, vec_add(body->position, rotate(&turn, offset)));
        av1_fn_001584a8(body, &at, 0, speed);
    } else {
        av1_fn_001584a8(body, 0, 0, speed);
    }
}
