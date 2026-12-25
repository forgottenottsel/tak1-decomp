#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;  /* 0x040 */
    u8 pad050[0x504];
    f32 speed;          /* 0x554 */
    u8 pad558[0x260];
    f32 attack_range;   /* 0x7b8 */
    u8 pad7bc[0x14];
    f32 time_left;      /* 0x7d0 */
    u8 pad7d4[0x58];
    f32 turn_speed;     /* 0x82c */
    u8 pad830[8];
    s32 kind;           /* 0x838 */
    u8 pad83c[4];
    ps2_u128 goal;      /* 0x840 */
} Gremlin;

extern void av1_fn_001847e8(void *self, s32 state);
extern s32 av1_fn_001c1950(ps2_u128 position); /* the nearest player */
extern void av1_fn_00311710(void *self, f32 speed);
extern void av1_fn_00329e40(void *self, const void *target, f32 speed, f32 seconds);

#define STATE_IDLE 0
#define STATE_ATTACK 4
#define STATE_WAIT 5

static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(sub, xyzw, a, a, b); return a; }
static __inline__ void flatten(ps2_u128 *v) { PS2_VU0J_SETI_K(y, *v, 0.0f); }

static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, products, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, a, b);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    PS2_MMI_W0_F(r, sum);
    return r;
}

/* Is a within that distance of b on the ground? */
static __inline__ s32 is_near(ps2_u128 a, ps2_u128 b, f32 distance) {
    ps2_u128 offset = minus(a, b);
    flatten(&offset);
    return dot(offset, offset) < distance * distance;
}

/* Runs to the goal, slowing down so as to stop there in time, and attacks when a player is close to the goal. */
void func_00187650(Gremlin *self, f32 seconds) {
    u8 can_attack;

    av1_fn_00329e40(self, &self->goal, self->turn_speed, 0.0f);
    if (self->time_left < 0.05f) {
        if (self->kind == 1) av1_fn_001847e8(self, STATE_WAIT);
        else av1_fn_001847e8(self, STATE_IDLE);
        return;
    }
    if (self->time_left < 1.0f) {
        f32 speed = self->speed;
        self->speed = speed - speed * speed / self->time_left * seconds;
    }
    av1_fn_00311710(self, self->speed);
    can_attack = is_near(((const Gremlin *)PS2_PTR(av1_fn_001c1950(self->position)))->position, self->goal, self->attack_range);
    if (can_attack) av1_fn_001847e8(self, STATE_ATTACK);
}
