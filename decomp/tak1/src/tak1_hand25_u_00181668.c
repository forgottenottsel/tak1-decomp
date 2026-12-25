#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Mat3;
typedef struct { u8 pad0[0x10]; s32 current; } ModeList;
typedef struct {
    u8 pad0[0x40];
    ps2_u128 pos;       /* 0x40 */
    Mat3 rot;           /* 0x50 */
    ModeList modes;     /* 0x74 */
    u8 blending;        /* 0x88 */
    u8 pad89[3];
    f32 blend_time;     /* 0x8c */
    f32 blend_left;     /* 0x90 */
    u8 pad94[0xc];
    ps2_u128 from_pos;  /* 0xa0 */
    Mat3 from_rot;      /* 0xb0 */
} Camera;
typedef struct { u8 pad0[0x24c]; s32 first; s32 pad250; s32 count; } Players;
typedef struct { u8 pad0[0x3e3c]; s32 camera; } Player;

enum { MODE_FIXED_OFFSET = 6, MODE_NORMAL = 10 };

extern s32 av1_fn_002be098(s32 thread, s32 stack);
extern s32 av1_fn_00226b30(void *modes, s32 mode);
extern void av1_fn_001b28d0(s32 mode, const void *offset);
extern void av1_fn_001b28e0(s32 mode, s32 target);
extern s32 av1_gp_00421f38; /* the players */

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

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

static __inline__ s32 current_mode(const ModeList *modes) { return modes->current; }
/* Switches the camera mode and, when blending is on, starts a blend from the current pose. */
static __inline__ void camera_set_mode(Camera *camera, s32 mode) {
    if (av1_fn_00226b30(&camera->modes, mode) != 0) {
        camera->blend_left = 0.0f;
        if (camera->blending) {
            camera->blend_left = camera->blend_time;
            camera->from_pos = camera->pos;
            copy_rot(&camera->from_rot, &camera->rot);
        }
    }
}

static __inline__ s32 first_player(const Players *players) { return players->count != 0 ? players->first : 0; }

/* Script op: turns the fixed-offset camera on the player on or off. */
void func_00181668(s32 thread, s32 stack) {
    s32 on = av1_fn_002be098(thread, stack);
    s32 player = first_player((const Players *)PS2_PTR(av1_gp_00421f38));
    Camera *camera = (Camera *)PS2_PTR(((const Player *)PS2_PTR(player))->camera);

    if (on != 0) {
        ps2_u128 offset = vec_make(-23.0f, 57.0f, 11.0f);
        s32 mode;
        camera_set_mode(camera, MODE_FIXED_OFFSET);
        mode = current_mode(&camera->modes);
        av1_fn_001b28e0(mode, player);
        av1_fn_001b28d0(mode, &offset);
    } else {
        camera_set_mode(camera, MODE_NORMAL);
    }
}
