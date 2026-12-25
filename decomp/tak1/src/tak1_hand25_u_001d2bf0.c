/* 0x1d2bf0: the first step on the ground after a fall kicks the player up a little, and foot contact is tracked. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c2978(s32 feet, s32 foot); /* the foot came down */
extern s32 av1_fn_001c29c0(s32 feet, s32 foot); /* the foot is down */
extern s32 av1_fn_001c2a08(s32 feet, s32 foot); /* the foot went up */
extern s32 av1_fn_001c19a0(s32 player, s32 sound, s32 a2, s32 a3, s32 a4, s32 a5);
extern s32 av1_fn_00226b80(s32 effects, s32 effect);
extern void av1_fn_001a76f8(s32 effect);

enum { FOOT_LEFT = 2, FOOT_RIGHT = 3 };

typedef struct { u8 pad0[0xa]; s16 material; } Surface;
typedef struct { u8 pad0[0xf0]; s32 surface; } Ground;
typedef struct {
    u8 pad0000[0x80];
    ps2_u128 position; /* 0x80 */
    u8 pad0090[0x14];
    s32 ground;        /* 0xa4 */
    u8 pad00a8[0x288];
    s32 feet;          /* 0x330 */
    u8 pad0334[0x3b08];
    s32 effects;       /* 0x3e3c */
} Player;
typedef struct {
    s32 player;
    u8 pad0004[0xf4c];
    u8 falling;        /* 0xf50 */
    u8 pad0f51[0x97];
    f32 height;        /* 0xfe8 */
    u8 kicked;         /* 0xfec */
    u8 pad0fed[0x33];
    u8 foot_down;      /* 0x1020 */
    u8 pad1021[3];
    s32 blocked;       /* 0x1024 */
    u8 pad1028[0x1d8];
    ps2_u128 velocity; /* 0x1200 */
} Walk;

#define PLAYER(self) ((Player *)PS2_PTR((self)->player))

static __inline__ ps2_u128 raised(ps2_u128 v, f32 by) {
    ps2_u128 amount, y;
    PS2_VU0J_QMTC2(amount, by);
    PS2_VU0J_VBC(add, y, x, y, amount, v);
    PS2_VU0J_VBCK_VF0(add, x, y, v, y);
    return v;
}

void func_001D2BF0(Walk *self) {
    s16 material = ((const Surface *)PS2_PTR(((const Ground *)PS2_PTR(PLAYER(self)->ground))->surface))->material;
    s32 left = av1_fn_001c2978(PLAYER(self)->feet, FOOT_LEFT);
    s32 right = av1_fn_001c2978(PLAYER(self)->feet, FOOT_RIGHT);
    s32 landed = (left != 0) | (right != 0);

    if (!landed) {
        u8 kind = (u8)material;
        if ((kind == 3 || kind == 7 || kind == 2 || kind == 9) && self->foot_down && self->blocked == 0) {
            av1_fn_001c19a0(self->player, 0xc04, 0, 0, 0, 1);
            if (self->height < 0.5f) {
                PLAYER(self)->position = raised(PLAYER(self)->position, 8.0f);
                self->kicked = 1;
                self->velocity = raised(self->velocity, 8.0f);
                av1_fn_001a76f8(av1_fn_00226b80(PLAYER(self)->effects + 0x74, 0xb));
            }
            self->falling = 0;
        }
    }
    if (av1_fn_001c29c0(PLAYER(self)->feet, FOOT_LEFT) || av1_fn_001c29c0(PLAYER(self)->feet, FOOT_RIGHT)) {
        self->foot_down = 1;
    }
    if (av1_fn_001c2a08(PLAYER(self)->feet, FOOT_LEFT) || av1_fn_001c2a08(PLAYER(self)->feet, FOOT_RIGHT)) {
        self->foot_down = 0;
    }
}
