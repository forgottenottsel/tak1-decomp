#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;    /* 0x040 */
    f32 matrix[9];        /* 0x050 */
    u8 pad074[0x30];
    s32 model;            /* 0x0a4 */
    u8 pad0a8[0x218];
    ps2_u128 rotation;    /* 0x2c0 */
} Actor;
typedef struct { u8 pad00[0xc8]; s32 actor; } Script;

extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* two pi */
extern f32 av1_g_0042b848; /* half pi */
extern const char av1_g_00423c00[]; /* "bThornOrang" */
extern f32 av1_fn_002be0f8(s32 script, s32 args);
extern s32 av1_fn_002be098(s32 script, s32 args);
extern void av1_fn_002bdfe0(s32 script, s32 args, f32 value);
extern void av1_fn_002bdf98(s32 script, s32 args, s32 value);
extern s32 av1_fn_002be530(s32 model, s32 args, const char *name);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);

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
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ f32 minus_x(f32 a, const ps2_u128 *b) { ps2_u128 d; f32 r; PS2_VU0J_QMTC2(d, a); PS2_VU0J_VBC(sub, x, x, d, d, *b); PS2_VU0J_QMFC2(r, d); return r; }
static __inline__ f32 minus_z(f32 a, const ps2_u128 *b) { ps2_u128 d; f32 r; PS2_VU0J_QMTC2(d, a); PS2_VU0J_VBC(sub, z, x, d, d, *b); PS2_VU0J_QMFC2(r, d); return r; }
static __inline__ f32 plus_y(f32 a, ps2_u128 b) { ps2_u128 d; f32 r; PS2_VU0J_QMTC2(d, a); PS2_VU0J_VBC(add, y, x, d, d, b); PS2_VU0J_QMFC2(r, d); return r; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, const ps2_u128 *b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, *b); return r; }

/* Vector turned by a 3x3 matrix. */
static __inline__ ps2_u128 rotate(const f32 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * m[0] + y * m[3] + z * m[6],
                    x * m[1] + y * m[4] + z * m[7],
                    x * m[2] + y * m[5] + z * m[8]);
}
static __inline__ ps2_u128 local_to_world(const Actor *actor, ps2_u128 v) { return vec_add(rotate(actor->matrix, v), &actor->position); }

/* Whether to use the first spot: less than a quarter turn away, and never for a model with "bThornOrang" set. */
static __inline__ s32 uses_first_spot(f32 turn, s32 model) {
    s32 ahead = 1;
    if (__builtin_fabsf(turn) >= av1_g_0042b848) ahead = 0;
    if (av1_fn_002be530(model, 3, av1_g_00423c00) != 0) ahead = 0;
    return ahead;
}

/* Script function: returns where to stand beside an actor (left or right side), the angle to face there and the side. */
void func_00161CE0(s32 script, s32 args) {
    f32 z = av1_fn_002be0f8(script, args);
    f32 x = av1_fn_002be0f8(script, args);
    const Actor *target = (const Actor *)PS2_PTR(av1_fn_002be098(script, args));
    if (target == 0) {
        av1_fn_002bdfe0(script, args, 0.0f);
        av1_fn_002bdfe0(script, args, 0.0f);
        av1_fn_002bdfe0(script, args, 0.0f);
        av1_fn_002bdfe0(script, args, 0.0f);
        av1_fn_002bdf98(script, args, 0);
    } else {
        ps2_u128 left;
        ps2_u128 right;
        const Actor *self;
        const ps2_u128 *spot;
        f32 heading;
        f32 angle;
        s32 side;
        left = vec_make(-1.0f, 0.0f, -0.45f);
        left = local_to_world(target, left);
        right = vec_make(-1.0f, 0.0f, 0.45f);
        right = local_to_world(target, right);
        self = (const Actor *)PS2_PTR(((const Script *)PS2_PTR(script))->actor);
        heading = av1_fn_0037cdc8(minus_x(x, &self->position), minus_z(z, &self->position));
        if (uses_first_spot(wrap_angle(lane_y(target->rotation) - heading), self->model)) {
            spot = &left;
            angle = lane_y(target->rotation);
            side = 0x300;
        } else {
            spot = &right;
            side = 0x400;
            angle = wrap_angle(plus_y(av1_g_0042b840, target->rotation));
        }
        av1_fn_002bdfe0(script, args, lane_x(*spot));
        av1_fn_002bdfe0(script, args, lane_y(*spot));
        av1_fn_002bdfe0(script, args, lane_z(*spot));
        av1_fn_002bdfe0(script, args, angle);
        av1_fn_002bdf98(script, args, side);
    }
}
