#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 ctx, s32 arg);
extern f32 av1_fn_002be0f8(s32 ctx, s32 arg);
extern void av1_fn_002bdf98(s32 ctx, s32 arg, s32 result);
extern s32 av1_fn_0031d358(void *actor);
extern s32 av1_fn_0031fdc8(s32 nav, s32 a1, f32 heading, f32 dist);
extern f32 av1_fn_00321548(void *actor, void *to, f32 dist);
extern void av1_fn_003215f0(s32 nav);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);

typedef struct Nav_307b18 {
    s32 pad00[2];
    s32 target;       /* 0x08 */
    s32 unk0c;
    s32 pad10[10];
    s32 ignore;       /* 0x38 */
} Nav_307b18;

typedef struct Actor_307b18 {
    s32 pad000[16];
    ps2_u128 pos;     /* 0x040 */
    s32 pad050[360];
    s32 nav;          /* 0x5f0 */
} Actor_307b18;

typedef struct Context_307b18 {
    s32 pad00[50];
    s32 actor;        /* 0xc8 */
} Context_307b18;

#define NAV(actor) ((Nav_307b18 *)PS2_PTR((actor)->nav))

static __inline__ void nav_set_target(Nav_307b18 *nav, s32 target) {
    nav->target = target;
    av1_fn_003215f0(PS2_ADDR(nav));
}

static __inline__ void nav_set_ignore(Nav_307b18 *nav, s32 ignore) {
    nav->ignore = ignore;
    av1_fn_003215f0(PS2_ADDR(nav));
}

/* a.x - b.x */
static __inline__ f32 sub_x(ps2_u128 a, ps2_u128 b) {
    f32 f;
    PS2_VU0J_VBC(sub, x, x, a, a, b);
    PS2_MMI_W0_F(f, a);
    return f;
}

/* a.z - b.z */
static __inline__ f32 sub_z(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    f32 f;
    PS2_VU0J_VBC(sub, z, z, r, a, b);
    PS2_MMI_PEXTUW_Z_W2_NV(f, r);
    return f;
}

/* Script op: can the actor walk to a target (an object, or a point read as z, x) without hitting anything? */
void func_00307B18(s32 ctx, s32 arg) {
    ps2_u128 goal;
    s32 ignore = av1_fn_002be098(ctx, arg);
    f32 reach = av1_fn_002be0f8(ctx, arg);
    f32 f;
    f32 dist;
    f32 heading;
    s32 target;
    s32 clear;
    Actor_307b18 *actor;
#if !defined(__mips__)
    goal = PS2_U128_ZERO;
#endif
    f = av1_fn_002be0f8(ctx, arg);
    { ps2_u128 v = goal; PS2_VU0J_SETI_K(z, v, f); goal = v; }
    f = av1_fn_002be0f8(ctx, arg);
    { ps2_u128 v = goal; PS2_VU0J_SETI_K(x, v, f); goal = v; }
    target = av1_fn_002be098(ctx, arg);
    { ps2_u128 v = goal; PS2_VU0J_SETI_K(y, v, 0.0f); goal = v; }
    if (target != 0) goal = ((Actor_307b18 *)PS2_PTR(target))->pos;
    actor = (Actor_307b18 *)PS2_PTR(((Context_307b18 *)PS2_PTR(ctx))->actor);
    av1_fn_0031d358(actor);
    heading = av1_fn_0037cdc8(sub_x(goal, actor->pos), sub_z(goal, actor->pos));
    dist = av1_fn_00321548(actor, &goal, reach);
    nav_set_target(NAV(actor), target);
    nav_set_ignore(NAV(actor), ignore);
    clear = av1_fn_0031fdc8(actor->nav, 0, heading, dist);
    nav_set_target(NAV(actor), 0);
    NAV(actor)->unk0c = 0;
    nav_set_ignore(NAV(actor), 0);
    av1_fn_002bdf98(ctx, arg, clear);
}
