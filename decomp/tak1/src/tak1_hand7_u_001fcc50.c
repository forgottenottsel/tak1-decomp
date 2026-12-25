#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Mat3;
typedef struct { ps2_u128 pos; Mat3 rot; } Pose;
typedef struct {
    u8 pad0[0x40];
    Pose pose;
    u8 pad80[0xc];
    f32 blend;
    f32 prev_blend;
    u8 pad94[0xc];
    Pose prev_pose;
} Body;

extern void av1_fn_0010e1c8(s32 a0, s32 a1);
extern void av1_fn_00124080(void *a0, s32 a1, s32 a2, f32 a3);
extern void *av1_fn_00136bf0(void);
extern void av1_fn_00138050(void *a0, f32 a1);
extern void av1_fn_00151640(void *a0, s32 a1);
extern s32 av1_fn_001be5d0(void *a0);
extern void av1_fn_001c70a0(void *a0, s32 a1);
extern void av1_fn_001c7128(void *a0, s32 a1);
extern void av1_fn_001fde00(void *a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_fn_00226b30(void *a0, s32 a1);
extern void av1_fn_002271f8(void *a0, f32 a1);
extern void av1_fn_002bf9a0(void *a0, f32 a1);
extern void *av1_fn_002dcdb8(void *a0, s32 a1);
extern u8 *av1_gp_00421628;

static __inline__ void copy_rot(Mat3 *d, const Mat3 *s) {
    d->m[0] = s->m[0];
    d->m[1] = s->m[1];
    d->m[2] = s->m[2];
    d->m[3] = s->m[3];
    d->m[4] = s->m[4];
    d->m[5] = s->m[5];
    d->m[6] = s->m[6];
    d->m[7] = s->m[7];
    d->m[8] = s->m[8];
}
static __inline__ void copy_pose(Pose *d, const Pose *s) {
    d->pos = s->pos;
    copy_rot(&d->rot, &s->rot);
}

/* Leaves the player's current action: snaps the body pose, resets the camera and restores the default state. */
void func_001FCC50(u8 *self) {
    Body *body = *(Body **)(*(u8 **)self + 0x3e3c);
    u8 *anim;
    s32 idle;

    av1_fn_002271f8(body, 1.0f);
    if (av1_fn_00226b30((u8 *)body + 0x74, *(s32 *)(self + 0xdc)) != 0) {
        body->prev_blend = body->blend;
        copy_pose(&body->prev_pose, &body->pose);
    }
    av1_fn_00138050(av1_fn_00136bf0(), *(f32 *)(self + 0xf4));
    if (*(s32 *)(self + 0xd8) != 0) {
        av1_fn_0010e1c8(*(s32 *)(self + 0xd8), 3);
    }
    *(s32 *)(self + 0xd8) = 0;
    idle = 14;
    av1_fn_001fde00(self, 0, 0, 0);
    av1_fn_001c7128(*(u8 **)self + 0x3e50, 1);
    anim = *(u8 **)self + 0x3e50;
    av1_fn_00151640(anim + 0x40, 44);
    *(s32 *)(anim + 0x23c) = idle;
    av1_fn_001c70a0(*(u8 **)self + 0x3e50, 1);
    av1_fn_00124080(av1_gp_00421628 + 0x5114, 0, 0, 0.0f);
    if (av1_fn_001be5d0(*(u8 **)self) != 0) {
        av1_fn_002bf9a0(av1_fn_002dcdb8(*(u8 **)self, *(*(u8 **)self + 0x42b3)), 1.0f);
    }
}
