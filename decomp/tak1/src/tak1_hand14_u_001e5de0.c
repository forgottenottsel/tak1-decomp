#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const char av1_g_00426ac0[]; /* "hardFallSpeed" */
extern const f32 av1_g_0042b844;  /* 2 pi */
extern const f32 av1_g_0042b860;  /* degrees to radians */
extern void av1_fn_001be208(s32 object, const char *name, s32 a2, f32 value);
extern void av1_fn_001d3540(void *a0);
extern void av1_fn_001dc460(void *a0);
extern void av1_fn_001f2948(void *a0);
extern void av1_fn_001f4100(void *a0);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d348(s32 block);

typedef struct { f32 sine, cosine; } Direction;
typedef struct {
    u8 pad_00[0x34];
    f32 angle_a;         /* 0x34, degrees */
    f32 angle_b;         /* 0x38, degrees */
    u8 pad_3c[4];
    f32 hard_fall_speed; /* 0x40 */
} Tuning;
typedef struct {
    s32 tuning;          /* 0x000: Tuning */
    u8 pad_004[0x1f8];
    s32 direction_count; /* 0x1fc */
} Settings;
typedef struct {
    s32 object;          /* 0x000 */
    u8 pad_004[0xe4];
    Settings settings;   /* 0x0e8 */
    u8 pad_2e8[0x974];
    u8 part_c5c[0x178];
    u8 part_dd4[0x100];
    u8 part_ed4[0xe0];
    f32 cosine_a;        /* 0xfb4 */
    f32 cosine_b;        /* 0xfb8 */
    s32 direction_count; /* 0xfbc */
    s32 directions;      /* 0xfc0: Direction[direction_count] */
} Player;

/* VU0 microprograms: argument in vf1.x, result in vf2.x. */
static __inline__ f32 vu0_cos(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0xb0, angle);
    return r;
}

static __inline__ f32 vu0_sin(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0x88, angle);
    return r;
}

/* Array allocation; the element constructor is empty but its loop is kept. */
static __inline__ s32 new_directions(s32 count) {
    s32 block = av1_fn_0021d208(count * (s32)sizeof(Direction));
    s32 left;
    for (left = count - 1; left != -1; left--) {
    }
    return block;
}

/* Start over with the current tuning: fall speed, two angle limits and the table of evenly spaced directions. */
void func_001E5DE0(Player *self) {
    Settings *settings = &self->settings;
    const Tuning *tuning;
    av1_fn_001f4100(settings);
    av1_fn_001be208(self->object, av1_g_00426ac0, 0, ((const Tuning *)PS2_PTR(self->settings.tuning))->hard_fall_speed);
    tuning = (const Tuning *)PS2_PTR(self->settings.tuning);
    self->cosine_a = vu0_cos(tuning->angle_a * av1_g_0042b860);
    self->cosine_b = vu0_cos(tuning->angle_b * av1_g_0042b860);
    if (self->direction_count != settings->direction_count) {
        s32 i;
        self->direction_count = settings->direction_count;
        if (self->directions != 0) {
            av1_fn_0021d348(self->directions);
        }
        self->directions = new_directions(self->direction_count);
        for (i = 0; i < self->direction_count; i++) {
            f32 angle = (f32)i * av1_g_0042b844 / (f32)self->direction_count;
            ((Direction *)PS2_PTR(self->directions))[i].sine = vu0_sin(angle);
            ((Direction *)PS2_PTR(self->directions))[i].cosine = vu0_cos(angle);
        }
    }
    av1_fn_001d3540(self->part_c5c);
    av1_fn_001dc460(self->part_dd4);
    av1_fn_001f2948(self->part_ed4);
}
