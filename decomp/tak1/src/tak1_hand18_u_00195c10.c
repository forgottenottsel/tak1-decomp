#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define TRAIL_COUNT 2

typedef struct { u8 is_used; u8 pad001[0x6bf]; } Trail;
typedef struct {
    u8 pad000[0x30];
    s32 vtable;               /* 0x030 */
    u8 pad034[0x1bc];
    s32 part_vtable;          /* 0x1f0 */
    u8 pad1f4[0x24];
    s32 timer_vtable;         /* 0x218 */
    u8 pad21c[0x434];
    s32 trails[TRAIL_COUNT];  /* 0x650 */
} Actor;

extern u8 av1_g_0042c8c0[8];   /* type record of the actor */
extern u8 av1_g_003ff2d0[];
extern u8 av1_g_003ff2f0[];
extern u8 av1_g_003ff398[];
extern s32 av1_gp_00424c98;    /* how many of these actors there are */
extern s32 av1_gp_00424c9c;    /* the trails they share */
extern s32 av1_fn_00195de0(void);
extern s32 av1_fn_0021ca78(s32 size, s32 alignment, s32 heap);
extern s32 av1_fn_00324b80(s32 self, void *type);

static __inline__ void trails_construct(s32 *trails, s32 count) {
    s32 i;
    (void)trails;
    for (i = count - 1; i != -1; i--) {
        /* a trail pointer has nothing to construct */
    }
}

/* Constructor; the first of these actors also makes the trails that all of them share. */
s32 func_00195C10(s32 memory) {
    Actor *self = (Actor *)PS2_PTR(memory);
    s32 i;

    av1_fn_00324b80(memory, av1_g_0042c8c0);
    self->part_vtable = PS2_ADDR(av1_g_003ff2f0);
    self->timer_vtable = PS2_ADDR(av1_g_003ff2d0);
    self->vtable = PS2_ADDR(av1_g_003ff398);
    trails_construct(self->trails, TRAIL_COUNT);
    av1_fn_00195de0();
    for (i = 0; i < TRAIL_COUNT; i++) self->trails[i] = 0;
    if (av1_gp_00424c98 == 0) {
        av1_gp_00424c9c = av1_fn_0021ca78(TRAIL_COUNT * sizeof(Trail), 16, 0);
        for (i = 0; i < TRAIL_COUNT; i++) ((Trail *)PS2_PTR(av1_gp_00424c9c))[i].is_used = 0;
    }
    av1_gp_00424c98++;
    return memory;
}
