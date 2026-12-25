#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00197538(s32);
extern void av1_fn_00197c28(s32, s32, s32);
extern void av1_fn_002174f0(const char *, ...);
extern void av1_fn_002de9f0(s32, const char *);
extern void av1_fn_002dea20(s32, const char *, void *);
extern s32 av1_fn_002debb0(s32, const char *);
extern const char av1_g_00424d20[];
extern const char av1_g_00424d30[];
extern const char av1_g_00424d40[];
extern const char av1_g_00424d50[];
extern const char av1_g_00424d60[];

/* One of the two swinging ropes; every pair holds the upper and the lower half. */
typedef struct {
    ps2_u128 points[4];
    f32 rest_pitch[2], rest_roll[2];
    f32 pitch[2], pitch_speed[2];
    f32 roll[2], roll_speed[2];
    f32 pitch_target[2], roll_target[2];
    u8 pad80[0x20];
} Rope;
typedef struct {
    u8 pad000[0x40]; ps2_u128 pos; u8 pad050[0x74]; u8 sounds[0x3dc]; f32 side; s32 rider; s32 last_rider; u8 pad4ac[0x44];
    Rope ropes[2]; f32 tilt; f32 tilt_speed; u8 pad638[0x1f8]; u64 flags;
} Bridge;

static __inline__ s32 same(f32 a, f32 b) {
    f32 d = a - b;
    s32 yes = 1;
    PS2_FPU_ABS_S(d, d);
    if (!(d < 0.001f)) yes = 0;
    return yes;
}

static __inline__ s32 is_still(f32 speed) {
    s32 yes = 1;
    PS2_FPU_ABS_S(speed, speed);
    if (!(speed < 0.001f)) yes = 0;
    return yes;
}

/* The rope that carries the weight: 0 on the far side, 1 on the near side. */
static __inline__ s32 loaded_rope(f32 side) {
    s32 rope = 1;
    if (side > 0.5f) rope = 0;
    return rope;
}

/* Moves the rope bridge for one step: creaks when it swings fast, updates both ropes and stops them once they hang still. */
void func_00198D58(Bridge *self, f32 step) {
    s32 i, j;
    if (!((u8)(self->flags >> 32) & 1)) return;
    if (step == 0.0f) return;
    {
        s32 sounds;
        f32 speed = self->ropes[loaded_rope(self->side)].roll_speed[0];
        PS2_FPU_ABS_S(speed, speed);
        if (speed > 2.5f) {
            sounds = PS2_ADDR(self->sounds);
            if (!av1_fn_002debb0(sounds, av1_g_00424d20) && !av1_fn_002debb0(sounds, av1_g_00424d30) &&
                !av1_fn_002debb0(sounds, av1_g_00424d40)) {
                av1_fn_002174f0(av1_g_00424d50);
                if (self->rider != 0) {
                    ps2_u128 offset;
                    PS2_VU0J_V3(sub, xyzw, offset, PS2_LQ(PS2_PTR(self->rider + 0x40)), self->pos);
                    av1_fn_002dea20(sounds, av1_g_00424d60, &offset);
                } else {
                    av1_fn_002de9f0(sounds, av1_g_00424d60);
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        Rope *rope = &self->ropes[i];
        for (j = 0; j < 2; j++) av1_fn_00197c28(PS2_ADDR(self), PS2_ADDR(rope), j);
        if (self->rider == 0 &&
            same(rope->pitch[0], rope->rest_pitch[0]) && (is_still(rope->pitch_speed[0]) & 0xff) &&
            same(rope->roll[0], rope->rest_roll[0]) && (is_still(rope->roll_speed[0]) & 0xff) &&
            same(rope->pitch[1], rope->rest_pitch[1]) && (is_still(rope->pitch_speed[1]) & 0xff) &&
            same(rope->roll[1], rope->rest_roll[1]) && (is_still(rope->roll_speed[1]) & 0xff) &&
            (is_still(self->tilt) & 0xff) && (is_still(self->tilt_speed) & 0xff)) {
            for (j = 0; j < 2; j++) {
                rope->pitch[j] = rope->rest_pitch[j];
                rope->pitch_target[j] = rope->rest_pitch[j];
                rope->pitch_speed[j] = 0.0f;
                rope->roll[j] = rope->rest_roll[j];
                rope->roll_target[j] = rope->rest_roll[j];
                rope->roll_speed[j] = 0.0f;
            }
            self->tilt = 0.0f;
            self->tilt_speed = 0.0f;
            self->side = 0.0f;
            av1_fn_00197538(PS2_ADDR(self));
            self->last_rider = 0;
            self->flags &= ~0x100000000ULL;
        }
    }
}
