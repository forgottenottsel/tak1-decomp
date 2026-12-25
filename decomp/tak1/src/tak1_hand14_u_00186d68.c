#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0xa4];
    s32 script;       /* 0xa4 */
    u8 pad0a8[0x710];
    f32 low_health;   /* 0x7b8 */
    u8 pad7bc[0x10];
    f32 health;       /* 0x7cc */
} Enemy;

extern u8 av1_g_0042cdf0[]; /* the random numbers */
extern s32 av1_fn_00186510(s32 enemy);
extern f32 av1_fn_00184770(s32 enemy);
extern s32 av1_fn_002be8c8(s32 script, s32);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern void av1_fn_001847e8(s32 enemy, s32 state);

/* An idle enemy decides between state 0 and 4; when hurt it rarely takes 0. */
void func_00186D68(s32 enemy) {
    const Enemy *self = (const Enemy *)PS2_PTR(enemy);
    f32 chance;

    if (!av1_fn_00186510(enemy)) return;
    if (!(av1_fn_00184770(enemy) <= 0.0f)) return;
    if ((s16)av1_fn_002be8c8(self->script, 0) == 0x400) return;
    chance = 0.5f;
    if (self->health < self->low_health) chance = 0.15f;
    if (av1_fn_002c5f90(av1_g_0042cdf0, 0.0f, 1.0f) < chance) av1_fn_001847e8(enemy, 0);
    else av1_fn_001847e8(enemy, 4);
}
