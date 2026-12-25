#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_004442a8[];
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;
extern f32 av1_g_0042b860;
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern void av1_fn_002bdf98(s32 script, s32 args, s32 result);
extern void av1_fn_002c3920(void *world, s32 event, void *query, s32 sender, s32 target);
extern void av1_fn_003290d8(s32 actor, f32 yaw, f32 duration, f32 delay);

typedef struct { u8 pad00[0x40]; ps2_u128 position; u8 pad50[0x270]; ps2_u128 rotation; } Actor;
typedef struct { u8 pad00[0xc8]; s32 actor; } Script;
/* Asks the world for the closest object to a point; the answer goes in `found`. */
typedef struct { ps2_u128 point; f32 distance; s32 found; } NearestQuery;

static __inline__ f32 to_radians(f32 degrees) { return av1_g_0042b860 * degrees; }

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}

static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ f32 flat_distance_squared(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    f32 result;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_VBC(add, z, x, d, d, d);
    PS2_VU0J_QMFC2(result, d);
    return result;
}
static __inline__ f32 sub_x(ps2_u128 a, ps2_u128 b) { ps2_u128 d; f32 r; PS2_VU0J_VBC(sub, x, x, d, a, b); PS2_VU0J_QMFC2(r, d); return r; }
static __inline__ f32 sub_y(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_VBC(sub, y, y, d, a, b); return vec_y(d); }
static __inline__ f32 sub_z(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_VBC(sub, z, z, d, a, b); return vec_z(d); }

/* Script test: turns the actor to the closest object within 4 units, unless it is already within 45 degrees; answers 1 if none is near. */
void func_00162570(s32 script, s32 args) {
    NearestQuery query;
    s32 none = 1;
    s32 actor = ((Script *)PS2_PTR(script))->actor;
    ps2_u128 target;
    ps2_u128 position;

    query.distance = 100000.0f;
    query.found = 0;
    query.point = ((Actor *)PS2_PTR(actor))->position;
    av1_fn_002c3920(av1_g_004442a8, 0x10000, &query, actor, 0);
    position = ((Actor *)PS2_PTR(actor))->position;
    target = ((Actor *)PS2_PTR(query.found))->position;
    if (flat_distance_squared(target, position) < 16.0f && __builtin_fabsf(sub_y(target, position)) < 0.5f) {
        f32 yaw;
        none = 0;
        yaw = av1_fn_0037cdc8(sub_x(target, position), sub_z(target, position));
        if (__builtin_fabsf(wrap_angle(yaw - vec_y(((Actor *)PS2_PTR(actor))->rotation))) < to_radians(45.0f)) {
            av1_fn_003290d8(actor, yaw + 0.175f, 1.0f / 6.0f, 0.0f);
        }
    }
    av1_fn_002bdf98(script, args, none);
}
