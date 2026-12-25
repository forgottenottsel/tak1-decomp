#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Point_2f7940 {
    f32 x;
    f32 y;
    f32 z;
} Point_2f7940;

typedef struct Rect_2f7940 {
    f32 min_x;
    f32 min_z;
    f32 max_x;
    f32 max_z;
} Rect_2f7940;

typedef struct Circle_2f7940 {
    s32 pad00[7];
    f32 radius;       /* 0x1c */
    s32 pad20;
    s32 center;       /* 0x24 */
} Circle_2f7940;

typedef struct Method_2f7940 {
    s16 delta;
    s16 pad;
    s32 fn;
} Method_2f7940;

typedef struct Actor_2f7940 {
    s32 pad000[12];
    s32 vtable;             /* 0x030 */
    s32 pad034[87];
    Circle_2f7940 circle;   /* 0x190 */
    s32 pad1b8[5];
    Rect_2f7940 sweep;      /* 0x1cc */
} Actor_2f7940;

static __inline__ ps2_u128 actor_velocity(Actor_2f7940 *actor) {
    Method_2f7940 *m = (Method_2f7940 *)PS2_PTR(actor->vtable) + 41;
    return PS2_CALLFN(ps2_u128, (s32), m->fn)(PS2_ADDR(actor) + m->delta);
}

static __inline__ ps2_u128 vec_splat(f32 s) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, s);
    return q;
}

/* v.x * s */
static __inline__ f32 mul_x(ps2_u128 v, f32 s) {
    ps2_u128 q = vec_splat(s);
    ps2_u128 r;
    s32 bits;
    f32 f;
    PS2_VU0J_VBC(mul, x, x, r, v, q);
    PS2_VU0J_QMFC2(bits, r);
    PS2_FPU_MTC1(f, bits);
    return f;
}

/* s * v.z */
static __inline__ f32 mul_z(f32 s, ps2_u128 v) {
    ps2_u128 q = vec_splat(s);
    ps2_u128 r;
    s32 bits;
    f32 f;
    PS2_VU0J_VBC(mul, z, x, r, q, v);
    PS2_VU0J_QMFC2(bits, r);
    PS2_FPU_MTC1(f, bits);
    return f;
}

static __inline__ void rect_set(Rect_2f7940 *r, f32 min_x, f32 min_z, f32 max_x, f32 max_z) {
    r->min_x = min_x;
    r->min_z = min_z;
    r->max_x = max_x;
    r->max_z = max_z;
}

/* Ground rectangle covered by an actor's circle while it moves for dt. */
void func_002F7940(Actor_2f7940 *self, f32 dt) {
    Circle_2f7940 *circle = &self->circle;
    Point_2f7940 *c = (Point_2f7940 *)PS2_PTR(circle->center);
    f32 min_x = c->x - circle->radius;
    f32 max_x = c->x + circle->radius;
    f32 min_z = c->z - circle->radius;
    f32 max_z = c->z + circle->radius;
    ps2_u128 vel = actor_velocity(self);
    f32 x;
    f32 z;
    PS2_MMI_W0_F(x, vel);
    if (x < 0.0f) {
        min_x += mul_x(vel, dt);
    } else {
        max_x += mul_x(vel, dt);
    }
    PS2_MMI_PEXTUW_Z_W2_NV(z, vel);
    if (z < 0.0f) {
        min_z += mul_z(dt, vel);
    } else {
        max_z += mul_z(dt, vel);
    }
    rect_set(&self->sweep, min_x, min_z, max_x, max_z);
}
