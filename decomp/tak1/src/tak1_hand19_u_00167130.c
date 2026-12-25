#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;    /* 0x040 */
    f32 rotation[9];      /* 0x050 */
    u8 pad074[0x37c];
    ps2_u128 aim;         /* 0x3f0 */
    f32 height;           /* 0x400 */
} Actor;
typedef struct { u8 pad00[0xc8]; s32 actor; } Script;
typedef struct { u8 pad00[0x78]; f32 gravity; } Physics;
typedef struct { u8 pad000[0x2a8]; Physics physics; } Player;
typedef struct { u8 pad000[0x24c]; s32 first; s32 pad250; s32 count; } Game;
/* The path of something thrown; `valid` says whether the target can be reached. */
typedef struct { u8 valid; u8 pad01[0x37]; f32 duration; u8 pad3c[0x14]; } Throw;

typedef struct { ps2_u128 v; } Vector;

extern s32 av1_gp_00421f38;
extern u8 av1_g_0042c9a0[16]; /* the hand, relative to the actor */
extern void *av1_fn_0021d158(s32 size);
extern void av1_fn_0021d2b8(void *memory);
extern s32 av1_fn_0018e340(void *memory, s32 kind, ps2_u128 position, s32 owner);
extern void av1_fn_002bdf98(void *script, s32 args, s32 value);
extern s32 av1_fn_002be098(void *script, s32 args);
extern f32 av1_fn_002be0f8(void *script, s32 args);
extern void *av1_fn_002d13f0(void *self, ps2_u128 from, ps2_u128 to, void *offset, s32 t0, s32 t1, f32 gravity);
extern void *av1_fn_002d1b08(void *self, f32 time);
extern void av1_fn_00305298(void *script, s32 args, s32 a2);
extern void av1_fn_00327d88(void *actor, ps2_u128 from, f32 gravity);

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 raised(ps2_u128 v, f32 by) {
    ps2_u128 y;
    PS2_VU0J_QMTC2(y, by);
    PS2_VU0J_VBC(add, y, x, y, y, v);
    PS2_VU0J_VBCK_VF0(add, x, y, v, y);
    return v;
}
static __inline__ ps2_u128 rotated(const f32 *m, const ps2_u128 *v) {
    f32 x = lane_x(*v);
    f32 y = lane_y(*v);
    f32 z = lane_z(*v);
    return vec_make(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}
static __inline__ s32 first_player(const Game *game) { return game->count ? game->first : 0; }
/* Script op: throws an actor's load and leaves a row of markers along its path. */
void func_00167130(Script *script, s32 args, s32 a2) {
    Actor *actor = (Actor *)PS2_PTR(script->actor);
    ps2_u128 from = vec_add(actor->position, rotated(actor->rotation, (const ps2_u128 *)(const void *)av1_g_0042c9a0));
    const Physics *physics = &((const Player *)PS2_PTR(first_player((const Game *)PS2_PTR(av1_gp_00421f38))))->physics;
    f32 margin;
    s32 markers;
    s32 i;
    av1_fn_00327d88(actor, from, physics->gravity);
    margin = av1_fn_002be0f8(script, args);
    markers = av1_fn_002be098(script, args);
    if (markers != 0) {
        Throw *path = (Throw *)av1_fn_0021d158(sizeof(Throw));
        Vector offset;
        path->valid = 0;
        offset.v = vec_make(0.0f, actor->height, 0.0f);
        av1_fn_002d13f0(path, from, actor->aim, &offset, 0, 0, -physics->gravity);
        if (path->valid) {
            f32 step = path->duration * (1.0f - (margin + margin));
            f32 time;
            step /= (f32)(markers + 1);
            time = path->duration * margin + step;
            for (i = 0; i < markers; i++, time += step) {
                ps2_u128 at = raised(*(const ps2_u128 *)av1_fn_002d1b08(path, time), 0.5f);
                av1_fn_002bdf98(script, args, av1_fn_0018e340(av1_fn_0021d158(0x6d0), 1, at, -2));
                av1_fn_00305298(script, args, a2);
            }
        }
        av1_fn_0021d2b8(path);
    }
}
