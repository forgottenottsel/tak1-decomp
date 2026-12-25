#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x10];
    s32 game;          /* 0x10 */
    u8 pad14[0x1c];
    ps2_u128 previous; /* 0x30 */
    u8 pad40[0x20];
    ps2_u128 position; /* 0x60 */
    u8 pad70[0x50];
    ps2_u128 velocity; /* 0xc0 */
} Tracker;
typedef struct { u8 pad0000[0x3e3c]; s32 timer; } Game;
typedef struct { u8 pad00[0x8c]; f32 elapsed; } Timer;

static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(sub, xyzw, a, a, b); return a; }

static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
static __inline__ s32 as_bits(f32 f) { union { f32 f; s32 i; } u; u.f = f; return u.i; }

static __inline__ ps2_u128 divided(ps2_u128 v, f32 by) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, 1.0f / as_float(as_bits(by)));
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

/* Sets the position and derives the velocity from the previous one, unless too little time has passed. */
void func_001B3860(Tracker *self, ps2_u128 position) {
    const Game *game = (const Game *)PS2_PTR(self->game);
    const Timer *timer = (const Timer *)PS2_PTR(game->timer);
    f32 elapsed;

    self->position = position;
    elapsed = timer->elapsed;
    if (elapsed < 0.1f) {
        self->previous = position;
        return;
    }
    self->velocity = divided(minus(position, self->previous), elapsed);
}
