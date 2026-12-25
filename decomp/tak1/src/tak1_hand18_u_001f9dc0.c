#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Body;
typedef struct { s32 body; u8 pad004[0x100]; s32 action; u8 is_playing; } State;

enum { ACTION_CLIMB = 10, ACTION_LAND = 18 };

#define BODY(self) ((Body *)PS2_PTR((self)->body))

extern s32 av1_fn_001c19a0(s32 body, s32 animation, s32 is_looped, s32 is_blended, s32 start, s32 layer);
extern void av1_fn_001fc550(void *self);

static __inline__ void rise(Body *body, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(add, y, x, k, k, body->position);
    PS2_VU0J_VBCK_VF0(add, x, y, body->position, k);
}
static __inline__ void play_idle(State *self) {
    self->is_playing = 0;
    av1_fn_001c19a0(self->body, 0x300, 1, 1, 0, 1);
}

/* Returns to the idle animation when a climb or a landing has ended. */
void func_001F9DC0(State *self) {
    switch (self->action) {
    case ACTION_CLIMB:
        play_idle(self);
        rise(BODY(self), 0.25f);
        break;
    case ACTION_LAND:
        av1_fn_001fc550(self);
        play_idle(self);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 19:
        break;
    }
}
