#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_004442a8[];
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern f32 av1_fn_002be0f8(void *script, s32 args);
extern void av1_fn_002bdfe0(void *script, s32 args, f32 result);
extern void av1_fn_002c3920(void *world, s32 event, void *query, s32 sender, s32 target);

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { Vec4 right, up, forward, origin; } Matrix;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 right, up, forward; } Matrix3;
typedef struct { u8 pad00[0x40]; ps2_u128 position; Matrix3 matrix; } Actor;
typedef struct { u8 pad00[0x10]; Matrix matrix; u8 pad50[0x78]; s32 actor; } Script;
/* Asks the world for the closest object to a point; the answer goes in `found`. */
typedef struct { ps2_u128 point; f32 distance; s32 found; } NearestQuery;

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 with_x(ps2_u128 v, f32 x) {
    ps2_u128 r = v;
    PS2_VU0J_SETI_K(x, r, x);
    return r;
}
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) {
    ps2_u128 r = v;
    PS2_VU0J_SETI_K(y, r, y);
    return r;
}
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 z) {
    ps2_u128 r = v;
    PS2_VU0J_SETI_K(z, r, z);
    return r;
}
static __inline__ f32 sub_x(ps2_u128 a, ps2_u128 b) { ps2_u128 d; f32 r; PS2_VU0J_VBC(sub, x, x, d, a, b); PS2_VU0J_QMFC2(r, d); return r; }
static __inline__ f32 sub_z(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_VBC(sub, z, z, d, a, b); return vec_z(d); }

static __inline__ ps2_u128 matrix_position(const Matrix *m) { return vec_make(m->origin.x, m->origin.y, m->origin.z); }
static __inline__ ps2_u128 vec3_load(const Vec3 *v) { return vec_make(v->x, v->y, v->z); }

static __inline__ ps2_u128 matrix3_forward(const Matrix3 *m) { return vec_make(m->forward.x, m->forward.y, m->forward.z); }

/* Script function: pops a point and returns how far the object closest to the script has to turn to face it. */
void func_0015FA00(Script *script, s32 args) {
    NearestQuery query;
    ps2_u128 blank;
    ps2_u128 target;
    ps2_u128 forward;
    const Actor *actor;
    f32 facing;

#if !defined(__mips__)
    blank = PS2_U128_ZERO;
#endif
    target = with_z(blank, av1_fn_002be0f8(script, args));
    target = with_y(target, av1_fn_002be0f8(script, args));
    target = with_x(target, av1_fn_002be0f8(script, args));
    query.found = 0;
    query.distance = 100000.0f;
    query.point = matrix_position(&script->matrix);
    av1_fn_002c3920(av1_g_004442a8, 0x10000, &query, script->actor, 0);
    actor = (const Actor *)PS2_PTR(query.found);
    forward = matrix3_forward(&actor->matrix);
    facing = av1_fn_0037cdc8(vec_x(forward), vec_z(forward));
    av1_fn_002bdfe0(script, args, wrap_angle(av1_fn_0037cdc8(sub_x(target, actor->position), sub_z(target, actor->position)) - facing));
}
