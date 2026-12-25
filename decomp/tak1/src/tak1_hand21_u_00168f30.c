#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x54];
    s32 room;          /* 0x0a4 */
    u8 pad0a8[0x218];
    ps2_u128 angles;   /* 0x2c0 */
} Body;
typedef struct { u8 pad000[0x40]; ps2_u128 position; } Object;
typedef struct { u8 pad000[0xc8]; s32 owner; } Script;

extern const f32 av1_g_0042b840; /* pi */
extern const f32 av1_g_0042b844; /* two pi */
extern const f32 av1_g_0042b860; /* one degree */
extern s32 av1_gp_0042161c;      /* the kind of a player */
extern s32 av1_fn_002be600(s32 room, s32 how, s32 kind);
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2 */
extern void av1_fn_002bdf98(void *script, s32 stack, s32 answer);

static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}
static __inline__ f32 magnitude(f32 v) { f32 r; PS2_FPU_ABS_S(r, v); return r; }
static __inline__ f32 minus_x(ps2_u128 a, ps2_u128 b) { f32 r; ps2_u128 d; PS2_VU0J_VBC(sub, x, x, d, a, b); PS2_VU0J_QMFC2(r, d); return r; }
static __inline__ f32 minus_z(ps2_u128 a, ps2_u128 b) { f32 r; ps2_u128 d; PS2_VU0J_VBC(sub, z, z, d, a, b); PS2_MMI_PEXTUW_Z_W2_NV(r, d); return r; }
static __inline__ f32 vec_y(ps2_u128 q) { f32 y; PS2_MMI_PROT3W_W1_NV(y, q); return y; }

/* Script op: is the owner turned toward the nearest player, give or take 120 degrees? */
void func_00168F30(Script *script, s32 stack) {
    s32 answer = 0;
    const Body *self = (const Body *)PS2_PTR(script->owner);
    s32 found = av1_fn_002be600(self->room, 3, av1_gp_0042161c);
    if (found) {
        ps2_u128 position = ((const Object *)PS2_PTR(found))->position;
        f32 heading = av1_fn_0037cdc8(minus_x(position, self->position), minus_z(position, self->position));
        f32 turn = wrap_angle(vec_y(self->angles) - heading);
        if (magnitude(turn) < 120.0f * av1_g_0042b860) answer = 1;
    }
    av1_fn_002bdf98(script, stack, answer);
}
