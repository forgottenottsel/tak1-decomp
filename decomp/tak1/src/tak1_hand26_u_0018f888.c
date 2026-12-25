#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_round.h"

typedef struct {
    u8 pad000[0x670];
    ps2_u128 rest;     /* 0x670 */
    u8 pad680[0x10];
    f32 time;          /* 0x690 */
} Floater;

extern f32 av1_g_003e29e0[]; /* one wave in 200 steps */
extern void av1_fn_0030beb8(void *self, f32 height);

static __inline__ f32 fraction(f32 x) { return x - ps2_truncate(x); }

static __inline__ f32 raised(ps2_u128 from, f32 by) {
    ps2_u128 v;
    f32 y;
    PS2_VU0J_QMTC2(v, by);
    PS2_VU0J_VBC(add, y, x, v, v, from);
    PS2_VU0J_QMFC2(y, v);
    return y;
}

/* Bobs up and down around the rest position, one wave every four seconds. */
void func_0018F888(Floater *self) {
    f32 waves = self->time * 0.25f;
    s32 step = (s32)ps2_floor(fraction(waves) * 200.0f);

    av1_fn_0030beb8(self, raised(self->rest, av1_g_003e29e0[step] * 0.25f + 0.5f));
}
