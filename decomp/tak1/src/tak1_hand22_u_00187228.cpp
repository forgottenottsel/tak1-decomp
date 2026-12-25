#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x768];
    f32 range;         /* 0x7b8 */
    u8 pad7bc[0xc];
    s32 state;         /* 0x7c8 */
    u8 pad7cc[0x18];
    u8 chasing;        /* 0x7e4 */
    u8 pad7e5[0x43];
    f32 anger;         /* 0x828 */
    u8 pad82c[0xc];
    s32 mode;          /* 0x838 */
    u8 pad83c[4];
    ps2_u128 home;     /* 0x840 */
} Creature;

extern "C" {
extern s32 av1_g_0042cdf0[2];
extern f32 av1_fn_00184770(s32 self);
extern void av1_fn_00184798(s32 self, f32 seconds);
extern void av1_fn_001847e8(s32 self, s32 state);
extern s32 av1_fn_00186510(s32 self);
extern void av1_fn_0018aca8(s32 self);
extern s32 av1_fn_001c1950(ps2_u128 position);
extern s32 av1_fn_002c5ee0(void *random, s32 low, s32 high);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
}

static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }

/* v.v */
static __inline__ f32 length_squared(ps2_u128 v) {
    ps2_u128 one;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, v, v, v);
    PS2_VU0J_ADDAY_H(acc, v);
    PS2_VU0J_MADDZ_H(one, one, acc, v);
    PS2_MMI_W0_F(r, one);
    return r;
}

/* True when the player is outside the creature's range around its home, ignoring height. */
static __inline__ bool player_left_range(const Creature *self) {
    const Creature *player = (const Creature *)PS2_PTR(av1_fn_001c1950(self->position));
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, player->position, self->home);
    d = with_y(d, 0.0f);
    return length_squared(d) > self->range * self->range * 1.1f;
}

/* Idle step: gives up a chase once the player leaves the range, otherwise waits and now and then changes state. */
extern "C" void func_00187228(s32 object) {
    Creature *self = (Creature *)PS2_PTR(object);

    if (!av1_fn_00186510(object)) return;
    if (self->anger > 0.1f) av1_fn_0018aca8(object);
    if (self->state == 2 && self->mode == 1 && player_left_range(self)) {
        self->chasing = 0;
        av1_fn_001847e8(object, 12);
        return;
    }
    if (av1_fn_00184770(object) <= 0.0f) {
        if (av1_fn_002c5ee0(av1_g_0042cdf0, 0, 1) == 0) {
            av1_fn_001847e8(object, 0);
        } else {
            av1_fn_00184798(object, av1_fn_002c5f90(av1_g_0042cdf0, 5.0f, 10.0f));
        }
    }
}
