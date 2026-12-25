#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Method { s16 delta; s16 pad; s32 fn; };
struct StickTable { u8 pad00[0x18]; Method direction; };
struct Stick { u8 pad00[0x14]; s32 table; };
struct Actor { u8 pad00[0xf4]; s32 blend; /* 0xf4: the motion being blended in */ };
struct Player {
    u8 pad0000[0xa4];
    s32 actor;          /* 0x00a4 */
    u8 pad00a8[0x174];
    Stick stick;        /* 0x021c */
    u8 pad0234[0x4228];
    u8 swimming;        /* 0x445c */
};
struct Rattle { u8 pad000[0xfec]; u8 swinging; /* 0xfec */ };
struct Gestures {
    s32 player;         /* 0x000 */
    u8 pad004[0x98];
    s32 rattle;         /* 0x09c */
    u8 pad0a0[0x110];
    u8 requested;       /* 0x1b0 */
};

extern "C" {
extern void av1_fn_001be1d8(s32 player, const void *name, s32 value, s32 a3);
extern s32 av1_fn_001c19a0(s32 player, s32 state, s32 a2, s32 a3, s32 a4, s32 a5);
extern s32 av1_fn_002be8c8(s32 actor, s32 channel);
extern u8 av1_g_003fce20[]; /* "rattleSwingRequest" */
}

#define PLAYER(self) ((Player *)PS2_PTR((self)->player))
#define RATTLE(self) ((Rattle *)PS2_PTR((self)->rattle))

static inline f32 absolute(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
static inline f32 length_squared(ps2_u128 v) {
    ps2_u128 one, squares, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
static inline bool is_zero(ps2_u128 v) { return absolute(length_squared(v)) < 1e-7f; }
static inline ps2_u128 call(const Stick *stick, const Method *method) {
    return PS2_CALLFN(ps2_u128, (s32), method->fn)(PS2_ADDR(stick) + method->delta);
}
static inline ps2_u128 stick_direction(const Player *player) {
    return call(&player->stick, &((const StickTable *)PS2_PTR(player->stick.table))->direction);
}
static inline bool is_swinging(const Gestures *self) { return RATTLE(self)->swinging; }

/* Starts swinging the rattle in the way that fits what the player does. */
extern "C" void func_001E42E8(Gestures *self) {
    s16 state = (s16)av1_fn_002be8c8(PLAYER(self)->actor, 0);

    self->requested = 0;
    if (state == 0x3a00) return;
    if (PLAYER(self)->swimming && is_swinging(self)) {
        av1_fn_001c19a0(self->player, 0x400, 0, 1, 1, 1);
    } else if (is_swinging(self) && is_zero(stick_direction(PLAYER(self)))) {
        av1_fn_001c19a0(self->player, 0x1900, 0, 1, 0, 1);
        av1_fn_001be1d8(self->player, av1_g_003fce20, 1, 0);
    } else if (state == 0x101 && is_swinging(self) && is_zero(stick_direction(PLAYER(self)))) {
        av1_fn_001c19a0(self->player, 0x1900, 0, 1, 0, 1);
        av1_fn_001be1d8(self->player, av1_g_003fce20, 1, 0);
    } else if (is_swinging(self)) {
        if (state == 0x1900) av1_fn_001c19a0(self->player, 0x100, 1, 1, 0, 1);
        switch (state) {
        case 0x101: case 0x102: case 0x103: case 0x104: case 0x105: case 0x300:
            av1_fn_001c19a0(self->player, 0x200, 0, 1, 1, 1);
            break;
        case 0x1900:
            break;
        }
    } else {
        switch (state) {
        case 0x101: case 0x102: case 0x103: case 0x104: case 0x105: case 0x300:
            av1_fn_001c19a0(self->player, 0x300, 0, 1, 1, 1);
            break;
        case 0x1900:
            break;
        }
    }
    if (((Actor *)PS2_PTR(PLAYER(self)->actor))->blend != 0) av1_fn_001be1d8(self->player, av1_g_003fce20, 1, 1);
}
