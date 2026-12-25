#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad; s32 fn; } Method;
typedef struct { u8 pad0[0x14]; s32 vtable; } Curve;
typedef struct { u8 pad0[4]; s32 curve; u8 pad8[8]; f32 time; } Mover;
typedef struct { u8 pad0[0x40]; ps2_u128 pos; u8 pad50[0x450]; Mover mover; } Actor;
typedef struct { u8 pad0[0xc8]; s32 actor; } Script;

extern f32 av1_fn_002be0f8(void *script, s32 arg);
extern s32 av1_fn_002be098(void *script, s32 arg);
extern void av1_fn_00322968(void *mover, void *points, s32 count, s32 flags);

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 s) {
    ps2_u128 k;
    ps2_u128 r;
    PS2_FPU_MFC1_Q(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
/* The points have a constructor with nothing in it. */
static __inline__ void points_init(void) {
    s32 n = 3;
    do {
        n--;
    } while (n != -1);
}
static __inline__ ps2_u128 curve_position(Curve *c, f32 time) {
    const Method *m = (const Method *)PS2_PTR(c->vtable) + 2;
    return PS2_CALLFN(ps2_u128, (s32, f32), m->fn)(PS2_ADDR(c) + m->delta, time);
}
static __inline__ ps2_u128 curve_direction(Curve *c, f32 time) {
    const Method *m = (const Method *)PS2_PTR(c->vtable) + 3;
    return PS2_CALLFN(ps2_u128, (s32, f32), m->fn)(PS2_ADDR(c) + m->delta, time);
}

/* Script op: moves the actor from the curve it is on to a point of another curve, along a Bezier curve. */
void func_0016B1E0(Script *script, s32 arg) {
    f32 time = av1_fn_002be0f8(script, arg);
    Curve *to = PS2_PTR(av1_fn_002be098(script, arg));
    Actor *actor = PS2_PTR(script->actor);
    ps2_u128 points[4];
    Mover *mover;
    points_init();
    points[0] = actor->pos;
    mover = &actor->mover;
    points[1] = vec_add(points[0], vec_scaled(curve_direction(PS2_PTR(mover->curve), mover->time), 4.0f));
    points[3] = curve_position(to, time);
    points[2] = vec_sub(points[3], vec_scaled(curve_direction(to, time), 4.0f));
    av1_fn_00322968(mover, points, 4, 0);
}
