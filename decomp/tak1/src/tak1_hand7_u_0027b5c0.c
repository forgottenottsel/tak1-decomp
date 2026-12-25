#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002829c8(void *pool, s32 count, s32 item_size, s32 a3, s32 t0);

typedef struct {
    u8 pad000[0x174];
    s32 pool[2];
    s32 count;       /* 0x17c */
    s32 pad180[2];
    s32 memory;      /* 0x188: four arrays of `count` words */
    s32 height;      /* 0x18c */
    s32 velocity;    /* 0x190 */
    s32 force;       /* 0x194 */
    s32 speed_sq;    /* 0x198 */
    f32 damping;     /* 0x19c */
} WaveGrid;

#define WORDS(p) ((s32 *)PS2_PTR(p))
#define FLOATS(p) ((f32 *)PS2_PTR(p))

/* Allocates the four per-point arrays of a wave simulation and clears them; every point starts with the
 * same squared wave speed. Returns 0 when there are no points. */
s32 func_0027B5C0(WaveGrid *self, s32 count, f32 speed, f32 damping) {
    s32 i;

    if (count == 0) return 0;
    self->damping = damping;
    speed = speed * speed;
    av1_fn_002829c8(self->pool, count, 0x10, 1, 0);
    self->height = self->memory;
    self->velocity = self->height + self->count * 4;
    self->force = self->velocity + self->count * 4;
    self->speed_sq = self->force + self->count * 4;
    for (i = 0; i < self->count; i++) {
        WORDS(self->height)[i] = 0;
        WORDS(self->velocity)[i] = 0;
        WORDS(self->force)[i] = 0;
        FLOATS(self->speed_sq)[i] = speed;
    }
    return 1;
}
