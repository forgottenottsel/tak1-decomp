#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x40]; ps2_u128 position; } Body;
typedef struct { s32 body; } Actor;
typedef struct { ps2_u128 from, to; } Ray;
typedef struct { ps2_u128 point; ps2_u128 normal; s32 surface[4]; } Hit;

extern s32 av1_fn_0025e228(void *world, void *ray, void *hit);
extern s32 av1_fn_0027b180(void *level, void *ray, void *hit);
extern s32 av1_g_00428c14;
extern s32 av1_g_0042cca4;

static __inline__ ps2_u128 from_f32(f32 f) { ps2_u128 r; PS2_VU0J_QMTC2(r, f); return r; }
/* `v` moved up by the first lane of `d`. */
static __inline__ ps2_u128 raised(ps2_u128 v, ps2_u128 d) {
    PS2_VU0J_VBC(add, y, x, d, d, v);
    PS2_VU0J_VBCK_VF0(add, x, y, v, d);
    return v;
}

/* `v` moved down by the first lane of `d`. */
static __inline__ ps2_u128 lowered(ps2_u128 v, ps2_u128 d) {
    PS2_VU0J_VBC(sub, x, y, d, v, d);
    PS2_VU0J_VBC_VF0(add, y, x, d, d);
    PS2_VU0J_VBCK_VF0(add, x, y, v, d);
    return v;
}

/* Finds the ground within ten units above and below the actor: -2 for world geometry, else the platform id; stores the hit point. */
s32 func_00203130(Actor *actor, ps2_u128 *point) {
    Ray ray;
    Hit hit;
    s32 on_world, ground;
    ps2_u128 center = ((Body *)PS2_PTR(actor->body))->position;
    ps2_u128 reach = from_f32(10.0f);
    ps2_u128 from = lowered(center, reach);
    ps2_u128 to = raised(center, reach);

    ray.from = from;
    ray.to = to;
    on_world = av1_fn_0025e228(PS2_PTR(av1_g_00428c14), &ray, &hit);
    ground = -2;
    if (on_world == 0) ground = av1_fn_0027b180(PS2_PTR(av1_g_0042cca4), &ray, &hit);
    *point = hit.point;
    return ground;
}
