/* 0x1c71e0: fires the weapon in the first slot. A shot also resets the recoil, and ends the shooting state of the player. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {

extern void *av1_fn_00151690(void *weapons, s32 slot);
extern void av1_fn_001c48a8(void *brain, s32 a1);
extern f32 av1_g_0043f9bc[]; /* seconds in this frame */

struct StateSlot { s32 pressed; s32 pad[2]; };
struct Brain { u8 pad0[0x18]; StateSlot slots[64]; s32 current; u8 pad31c[4]; s32 next; };
struct Player { u8 pad0[0x3e48]; s32 brain; u8 pad3e4c[0x254]; f32 recoil; };
struct Method { s16 adjust; s16 index; s32 call; };
struct Weapon { u8 pad0[0x54]; s32 methods; };
struct Shooter {
    u8 pad000[0x40];
    u8 weapons[0x1fc];
    s32 state;         /* 0x23c */
    u8 aim[0x10];      /* 0x240 */
    f32 power;         /* 0x250 */
    u8 pad254[2];
    u8 fired;          /* 0x256 */
    u8 has_target;     /* 0x257 */
    u8 pad258[8];
    u8 target[0x10];   /* 0x260 */
    u8 hand;           /* 0x270 */
    u8 pad271[0xb];
    s32 player;        /* 0x27c */
};
#define PLAYER(self) ((Player *)PS2_PTR((self)->player))
#define BRAIN(self) ((const Brain *)PS2_PTR(PLAYER(self)->brain))

enum { STATE_AIM = 0x1b, STATE_AIM_WALK = 0x1c, STATE_AIM_RUN = 0x1d, METHOD_FIRE = 2 };

static __inline__ bool is_state(s32 a, s32 b) { return a == b; }
/* The state is the current one, the next one, or asked for. */
static __inline__ bool in_state(const Brain *brain, s32 state) {
    return is_state(brain->current, state) || is_state(brain->next, state) || brain->slots[state].pressed != 0;
}

void func_001C71E0(Shooter *self) {
    Weapon *weapon = (Weapon *)av1_fn_00151690(self->weapons, 1);
    if (weapon == 0) return;
    {
        const Method *fire = &((const Method *)PS2_PTR(weapon->methods))[METHOD_FIRE];
        PS2_CALLFN(void, (s32, s32, s32, s32, void *, s32, u8 *, void *, s32, f32), fire->call)
            (PS2_ADDR(weapon) + fire->adjust, self->player, self->state, self->hand, self->aim, (s16)(av1_g_0043f9bc[0] * 300.0f),
             &self->fired, self->has_target ? self->target : 0, 0, self->power);
    }
    if (self->fired) {
        PLAYER(self)->recoil = 1.0f;
        self->fired = 0;
        if (in_state(BRAIN(self), STATE_AIM) || in_state(BRAIN(self), STATE_AIM_RUN) || in_state(BRAIN(self), STATE_AIM_WALK)) {
            av1_fn_001c48a8(PS2_PTR(PLAYER(self)->brain), 1);
        }
    }
}

}
