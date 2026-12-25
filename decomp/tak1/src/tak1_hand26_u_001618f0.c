#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const char av1_g_00423c00[];
extern f32 av1_g_00423c0c[];
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;
extern void av1_fn_002bdf98(void *script, s32 args, s32 value);
extern void av1_fn_002bdfe0(void *script, s32 args, f32 value);
extern s32 av1_fn_002be098(void *script, s32 args);
extern s32 av1_fn_002be530(s32 pad, s32 mode, const char *name);

typedef struct { ps2_u128 q; } Point;
typedef struct { f32 m[9]; } Matrix3;   /* rows: right, up, forward */
typedef struct { u8 pad000[0x104]; u32 flags; } Pad;
typedef struct { u8 pad00[0xc8]; s32 actor; } Script;
typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;   /* 0x040 */
    Matrix3 facing;      /* 0x050 */
    u8 pad074[0x30];
    s32 pad;             /* 0x0a4: Pad */
    u8 pad0a8[0x218];
    ps2_u128 rotation;   /* 0x2c0 */
} Actor;

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 rotate(const ps2_u128 *p, const Matrix3 *m) {
    ps2_u128 v = *p;
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4] + z * m->m[7], x * m->m[2] + y * m->m[5] + z * m->m[8]);
}

/* Squared length on the ground, height ignored. */
static __inline__ f32 ground_length_squared(ps2_u128 v) {
    ps2_u128 squares;
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_VBCK(add, z, x, squares, squares, squares);
    return vec_x(squares);
}

/* angle + the rotation about y. */
static __inline__ f32 yaw_plus(f32 angle, ps2_u128 rotation) {
    ps2_u128 a;
    PS2_VU0J_QMTC2(a, angle);
    PS2_VU0J_VBC(add, y, x, a, a, rotation);
    return vec_x(a);
}

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}

/* A place given in the space of an actor, in the world. */
static __inline__ ps2_u128 place_beside(const Actor *actor, const ps2_u128 *offset) { return vec_add(rotate(offset, &actor->facing), actor->position); }

/* Script command: finds the place to stand beside the target, behind or in front of it, whichever is nearer.
 * Pushes the place, the yaw to face and the animation to play. */
void func_001618F0(Script *script, s32 args) {
    Point behind;
    Point ahead;
    const Point *place;
    const Actor *actor;
    f32 behind_distance;
    f32 ahead_distance;
    f32 yaw;
    s32 pad;
    s32 forced;
    s32 animation;
    const Actor *target = (const Actor *)PS2_PTR(av1_fn_002be098(script, args));

    if (target == 0) {
        av1_fn_002bdfe0(script, args, 0.0f);
        av1_fn_002bdfe0(script, args, 0.0f);
        av1_fn_002bdfe0(script, args, 0.0f);
        av1_fn_002bdfe0(script, args, 0.0f);
        av1_fn_002bdf98(script, args, 0);
        return;
    }
    behind.q = vec_make(-1.0f, 0.0f, -0.45f);
    behind.q = place_beside(target, &behind.q);
    ahead.q = vec_make(-1.0f, 0.0f, 0.45f);
    actor = (const Actor *)PS2_PTR(script->actor);
    ahead.q = place_beside(target, &ahead.q);
    behind_distance = ground_length_squared(vec_sub(actor->position, behind.q));
    ahead_distance = ground_length_squared(vec_sub(actor->position, ahead.q));
    pad = actor->pad;
    if (((const Pad *)PS2_PTR(pad))->flags & 1) ahead_distance = av1_g_00423c0c[0];
    forced = av1_fn_002be530(pad, 3, av1_g_00423c00) != 0;
    if (behind_distance <= ahead_distance && !forced) {
        place = &behind;
        animation = 0x300;
        yaw = vec_y(target->rotation);
    } else {
        place = &ahead;
        animation = 0x400;
        yaw = wrap_angle(yaw_plus(av1_g_0042b840, target->rotation));
    }
    av1_fn_002bdfe0(script, args, vec_x(place->q));
    av1_fn_002bdfe0(script, args, vec_y(place->q));
    av1_fn_002bdfe0(script, args, vec_z(place->q));
    av1_fn_002bdfe0(script, args, yaw);
    av1_fn_002bdf98(script, args, animation);
}
