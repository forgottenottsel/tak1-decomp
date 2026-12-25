#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 index; s32 call; } Method;
typedef struct {
    u8 pad00[0x18];
    Method position_at; /* 0x18 */
    Method nearest;     /* 0x20 */
} PathVtable;
typedef struct { u8 pad00[0x14]; s32 vtable; } Path;
typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;  /* 0x040 */
    u8 pad050[0x30];
    ps2_u128 rotation;  /* 0x080 */
    u8 pad090[0x2f4];
    f32 heading;        /* 0x384 */
} Actor;
typedef struct { f32 x, y, z; } Angles;
typedef struct { u8 pad00[0xc8]; s32 owner; } Script;
typedef struct { u8 pad000[0x24c]; s32 player; u8 pad250[4]; s32 has_player; } Game;

extern s32 av1_gp_00421f38;               /* the game */
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844; /* pi and 2 pi */
extern s32 av1_fn_002be098(s32 script, s32 index);
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2f */

static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
static __inline__ f32 path_nearest(s32 path, ps2_u128 position) {
    const PathVtable *v = (const PathVtable *)PS2_PTR(((const Path *)PS2_PTR(path))->vtable);
    return PS2_CALLFN(f32, (s32, ps2_u128), v->nearest.call)(path + v->nearest.adjust, position);
}
static __inline__ ps2_u128 path_position_at(s32 path, f32 distance) {
    const PathVtable *v = (const PathVtable *)PS2_PTR(((const Path *)PS2_PTR(path))->vtable);
    return PS2_CALLFN(ps2_u128, (s32, f32), v->position_at.call)(path + v->position_at.adjust, distance);
}
static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ f32 heading_of(ps2_u128 direction) {
    f32 heading = av1_fn_0037cdc8(lane_x(direction), lane_z(direction));
    wrap_angle(heading); /* the result is not used, so the heading stays as it is */
    return heading;
}
static __inline__ s32 player_of(const Game *game) { return game->has_player ? game->player : 0; }

/* Script command: the heading of the path beside the owner; the given actor is turned that way too. */
void func_00175680(s32 script, s32 index) {
    s32 target = av1_fn_002be098(script, index);
    Angles *angles = (Angles *)PS2_PTR(av1_fn_002be098(script, index));
    s32 path = av1_fn_002be098(script, index);
    const Actor *owner = (const Actor *)PS2_PTR(((const Script *)PS2_PTR(script))->owner);
    f32 heading = heading_of(path_position_at(path, path_nearest(path, owner->position)));

    angles->y = heading;
    if (target != 0) {
        Actor *actor = (Actor *)PS2_PTR(target);
        actor->rotation = owner->rotation;
        if (target == player_of((const Game *)PS2_PTR(av1_gp_00421f38))) actor->heading = heading;
    }
}
