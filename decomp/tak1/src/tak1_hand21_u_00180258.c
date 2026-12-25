#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad000[0x40]; ps2_u128 position; u8 pad050[0x334]; f32 heading; /* 0x384 */ } Object;
typedef struct { u8 pad000[0x24c]; s32 players[2]; s32 count; /* 0x254 */ } Players;

extern const f32 av1_g_0042b840; /* pi */
extern const f32 av1_g_0042b844; /* two pi */
extern s32 av1_g_0042820c;       /* the level */
extern s32 av1_gp_00421f38;      /* the players */
extern f32 av1_fn_002be0f8(s32 thread, s32 stack);
extern void *av1_fn_00226b80(void *list, s32 kind);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);

static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}
static __inline__ f32 minus_x(ps2_u128 a, ps2_u128 b) { f32 r; ps2_u128 d; PS2_VU0J_VBC(sub, x, x, d, a, b); PS2_VU0J_QMFC2(r, d); return r; }
static __inline__ f32 minus_z(ps2_u128 a, ps2_u128 b) { f32 r; ps2_u128 d; PS2_VU0J_VBC(sub, z, z, d, a, b); PS2_MMI_PEXTUW_Z_W2_NV(r, d); return r; }
static __inline__ Object *first_player(void) {
    const Players *players = (const Players *)PS2_PTR(av1_gp_00421f38);
    Object *found = 0;
    if (players->count != 0) found = (Object *)PS2_PTR(players->players[0]);
    return found;
}
static __inline__ f32 mix(f32 from, f32 to, f32 part) { return (to - from) * part + from; }

/* Script op: turns the player by the popped part of the way toward the object of kind 10. */
void func_00180258(s32 thread, s32 stack) {
    f32 part = av1_fn_002be0f8(thread, stack);
    const Object *target = (const Object *)av1_fn_00226b80((u8 *)PS2_PTR(av1_g_0042820c) + 0x74, 10);
    ps2_u128 goal = target->position;
    Object *self = first_player();
    f32 heading = wrap_angle(av1_fn_0037cdc8(minus_x(goal, self->position), minus_z(goal, self->position)));
    self->heading = mix(self->heading, heading, part);
}
