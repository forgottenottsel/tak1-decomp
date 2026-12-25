#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;  /* 0x040 */
    u8 pad050[0x30];
    ps2_u128 velocity;  /* 0x080 */
    u8 pad090[0x4e4];
    u8 is_jumping;      /* 0x574 */
    u8 pad575[0x13];
    f32 gravity;        /* 0x588 */
    u8 pad58c[4];
    u8 path[0x70];      /* 0x590: starts with a yes/no byte */
} Walker;

extern s32 av1_fn_002d13f0(void *path, ps2_u128 from, ps2_u128 to, void *velocity, s32 a, s32 b, f32 gravity);
extern s32 av1_fn_0032ee80(void *self);

static __inline__ void set_y(ps2_u128 *to, f32 y) {
    ps2_u128 v = *to;
    PS2_VU0J_SETI_K(y, v, y);
    *to = v;
}

/* Starts a jump to a place with the given upward speed, and tells whether there is a path to it. */
u8 func_0030E338(Walker *self, const ps2_u128 *to, void *unused, f32 speed) {
    (void)unused;
    set_y(&self->velocity, speed);
    av1_fn_002d13f0(self->path, self->position, *to, &self->velocity, 0, 0, self->gravity);
    self->is_jumping = self->path[0];
    av1_fn_0032ee80(self);
    return self->is_jumping;
}
