#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042ac64;

typedef struct {
    s32 f00;             /* 0x00 */
    s32 state;           /* 0x04 */
    s32 f08;             /* 0x08 */
    s32 f0c;             /* 0x0c */
    ps2_u128 position;   /* 0x10 */
    u8 pad_20[0x70];
} Point;                 /* 0x90 bytes */

typedef struct {
    u8 pad_00[8];
    s32 count;           /* 0x08 */
    u8 pad_0c[0x48];
    s32 points;          /* 0x54: Point[] */
} Trail;

typedef struct {
    u8 pad_000[0x4a0];
    Trail trail;         /* 0x4a0 */
    u8 pad_4f8[0x198];
    u32 flags;           /* 0x690 */
    s32 active;          /* 0x694 */
    s32 index;           /* 0x698 */
    s32 positions;       /* 0x69c: ps2_u128[] */
    u8 pad_6a0[0x18];
    s32 f6b8;            /* 0x6b8 */
} Object;

#define ENABLED 1
#define POINTS(trail) ((Point *)PS2_PTR((trail)->points))

static __inline__ void trail_move(Trail *trail, s32 i, ps2_u128 position) {
    if (i >= 0 && i < trail->count) {
        POINTS(trail)[i].f08 = 0;
        POINTS(trail)[i].position = position;
    }
}

static __inline__ void trail_set_state(Trail *trail, s32 i, s32 state) {
    if (i >= 0 && i < trail->count) {
        POINTS(trail)[i].state = state;
    }
}

/* Puts the current point back to its own position. */
void func_00323CC8(Object *self) {
    if ((self->flags & ENABLED) && self->active) {
        trail_move(&self->trail, self->index, ((const ps2_u128 *)PS2_PTR(self->positions))[self->index]);
        trail_set_state(&self->trail, self->index, av1_gp_0042ac64);
        self->active = 0;
        self->f6b8 = 0;
    }
}
