#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0xd4];
    f32 height;   /* 0xd4 */
    f32 rate;     /* 0xd8 */
    f32 hold;     /* 0xdc: seconds before the wave dies down */
    f32 phase;    /* 0xe0 */
} Wave;

extern f32 av1_g_0043f9bc[]; /* seconds since the last frame */

/* Moves a number towards 0 by `step`, without passing it. */
static __inline__ void towards_zero(f32 *value, f32 step) {
    if (*value > 0.0f) {
        *value -= step;
        if (*value < 0.0f) *value = 0.0f;
    } else if (*value < 0.0f) {
        *value += step;
        if (*value > 0.0f) *value = 0.0f;
    }
}

/* VU0 program 0x88: sine. */
static __inline__ f32 sine(f32 angle) { f32 s; PS2_VU0J_MICRO1(s, 0x88, angle); return s; }

/* The vector with y raised by a number. */
static __inline__ ps2_u128 raised(ps2_u128 v, f32 by) {
    ps2_u128 y;
    PS2_VU0J_QMTC2(y, by);
    PS2_VU0J_VBC(add, y, x, y, y, v);
    PS2_VU0J_VBCK_VF0(add, x, y, v, y);
    return v;
}

/* Bobs a position up and down on a wave that dies down once its hold time is over. */
ps2_u128 func_00227200(Wave *self, const ps2_u128 *position) {
    f32 elapsed = av1_g_0043f9bc[0];
    ps2_u128 at = *position;
    towards_zero(&self->hold, elapsed);
    if (self->hold == 0.0f) towards_zero(&self->height, elapsed * 0.1f);
    if (self->height > 0.0f) self->phase += self->rate * elapsed;
    else self->phase = 0.0f;
    return raised(at, self->height * sine(self->phase));
}
