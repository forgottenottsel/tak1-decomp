#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[3][3]; } Rotation;
typedef struct { u8 pad00[0x40]; ps2_u128 position; Rotation rotation; } Player;
typedef struct { u8 pad000[0x24c]; s32 player; u8 pad250[4]; s32 player_count; } Game;

extern f32 av1_fn_002be0f8(s32 thread, s32 stack);               /* takes a number from the script's stack */
extern void av1_fn_002bdf98(s32 thread, s32 stack, s32 result);  /* gives the script its answer */
extern void av1_fn_002174f0(const char *format, ...);            /* prints a debug message */
extern void *av1_gp_00421f38;                                    /* the game */
extern const char av1_g_00424128[];

static __inline__ ps2_u128 with_x(ps2_u128 v, f32 x) { PS2_VU0J_SETI_K(x, v, x); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 z) { PS2_VU0J_SETI_K(z, v, z); return v; }
static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, products, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, a, b);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}

/* The length as the game's own number: an f32 in the low lane of a quadword. */
static __inline__ ps2_u128 length_number(ps2_u128 v) { ps2_u128 number; f32 r; PS2_FPU_SQRT_S(r, dot(v, v)); PS2_FPU_MFC1_Q(number, r); return number; }
static __inline__ f32 length(ps2_u128 v) { f32 r; PS2_MMI_W0_F(r, length_number(v)); return r; }

static __inline__ ps2_u128 times(ps2_u128 v, f32 k) { ps2_u128 q; PS2_VU0J_QMTC2(q, k); PS2_VU0J_VBC(mul, x, xyzw, v, v, q); return v; }
static __inline__ ps2_u128 unit(ps2_u128 v) { return times(v, 1.0f / length(v)); }

static __inline__ ps2_u128 forward_of(const Rotation *r) { return vector(r->m[2][0], r->m[2][1], r->m[2][2]); }

static __inline__ s32 active_player(const Game *game) {
    if (game->player_count) return game->player;
    return 0;
}

/* Script function: takes a point (z, y, x) and answers whether it lies in front of the player. */
void func_0017BBC8(s32 thread, s32 stack) {
    ps2_u128 blank, only_z, y_and_z, point, away;
    const Player *player;
    s32 in_front = 0;
    f32 facing;

#if !defined(__mips__)
    blank = PS2_U128_ZERO; /* the console leaves the fourth lane as it was */
#endif
    only_z = with_z(blank, av1_fn_002be0f8(thread, stack));
    y_and_z = with_y(only_z, av1_fn_002be0f8(thread, stack));
    point = with_x(y_and_z, av1_fn_002be0f8(thread, stack));
    player = (const Player *)PS2_PTR(active_player((const Game *)av1_gp_00421f38));
    away = unit(minus(point, player->position));
    facing = dot(away, forward_of(&player->rotation));
    if (facing > 0.0f) in_front = 1;
    av1_fn_002174f0(av1_g_00424128, (f64)facing);
    av1_fn_002bdf98(thread, stack, in_front);
}
