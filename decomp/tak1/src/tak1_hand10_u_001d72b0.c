#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const f32 av1_g_0042b848; /* pi / 2 */

typedef struct {
    u8 pad_000[0x298];
    s8 field_298;
    u8 pad_299[3];
    f32 turn;        /* 0x29c */
    f32 turn_rate;   /* 0x2a0 */
    s8 lean_active;  /* 0x2a4 */
    u8 pad_2a5[3];
    f32 lean;        /* 0x2a8 */
    f32 lean_rate;   /* 0x2ac */
} Pose;

typedef struct {
    u8 pad_00[0x9c];
    s32 pose;        /* Pose */
    u8 pad_a0[0x34];
    f32 lean_rate;   /* 0xd4 */
    f32 turn_scale;  /* 0xd8 */
    u8 pad_dc[0xc];
    f32 turn_rate;   /* 0xe8 */
} Rider;

static __inline__ void pose_set_lean(Pose *pose, f32 lean, f32 rate) {
    pose->lean_active = 1;
    if (lean < -av1_g_0042b848) {
        pose->lean = -av1_g_0042b848;
    } else if (lean > av1_g_0042b848) {
        pose->lean = av1_g_0042b848;
    } else {
        pose->lean = lean;
    }
    pose->lean_rate = rate;
}

static __inline__ void pose_set_turn(Pose *pose, f32 turn, f32 rate) {
    pose->field_298 = 0;
    pose->turn = turn;
    pose->turn_rate = rate;
}

/* Steers the rider's pose from the stick: `lean` as a fraction of a quarter turn, `turn` scaled and mirrored. */
void func_001D72B0(Rider *self, f32 turn, f32 lean) {
    pose_set_lean((Pose *)PS2_PTR(self->pose), lean * av1_g_0042b848, self->lean_rate);
    pose_set_turn((Pose *)PS2_PTR(self->pose), -turn * self->turn_scale, self->turn_rate);
}
