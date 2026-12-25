#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 words[4]; } Path;
typedef struct { s32 words[2]; } Curve;

typedef struct {
    u8 pad00[0x10];
    ps2_u128 eye;         /* 0x10 */
    ps2_u128 target;      /* 0x20 */
    ps2_u128 eye_end;     /* 0x30 */
    ps2_u128 target_end;  /* 0x40 */
    ps2_u128 eye_start;   /* 0x50 */
    ps2_u128 target_start; /* 0x60 */
    f32 eye_time;         /* 0x70: seconds that the move takes */
    f32 eye_left;         /* 0x74: seconds until its end */
    f32 target_time;      /* 0x78 */
    f32 target_left;      /* 0x7c */
    Path eye_path;        /* 0x80 */
    Curve eye_curve;      /* 0x90 */
    Path target_path;     /* 0x98 */
    Curve target_curve;   /* 0xa8 */
    s32 sound;            /* 0xb0 */
    u8 is_over;           /* 0xb4 */
    u8 padb5[3];
    s32 message;          /* 0xb8: what to tell everyone at the end */
} CutScene;

extern void av1_fn_0021d2b8(s32 sound);
extern void av1_fn_002c3920(void *messages, s32 message, s32 a2, s32 a3, s32 target);
extern void av1_fn_002b88a8(s32 sound, s32 channel, u16 ticks);
extern s32 av1_fn_002278e0(const void *path);  /* is there one */
extern s32 av1_fn_00227628(const void *curve); /* is there one */
extern f32 av1_fn_00227638(const void *curve, f32 time);
extern void av1_fn_002278f0(const void *path, void *point, s32 a2, f32 share);
extern ps2_u128 av1_fn_00227d88(const void *from, const void *to, f32 share);
extern void av1_fn_002269d0(const void *eye, const void *target, const void *up, void *view);
extern u8 av1_g_004442a8[]; /* the messages */
extern f32 av1_g_0043f9bc[]; /* seconds since the last frame */

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Camera cut-scene step: ends or updates the sound, moves the eye and the target along their paths or straight lines,
 * then builds the view matrix from both. */
void func_00227B00(CutScene *self, void *view) {
    ps2_u128 up;
    f32 share;

    if (self->sound) {
        if (self->is_over) {
            av1_fn_0021d2b8(self->sound);
            self->sound = 0;
            self->is_over = 0;
            if (self->message) av1_fn_002c3920(av1_g_004442a8, self->message, 0, 0, 0);
        } else {
            av1_fn_002b88a8(self->sound, 3, (s32)(av1_g_0043f9bc[0] * 300.0f));
        }
    }
    up = vec3(0.0f, 1.0f, 0.0f);
    if (self->eye_left > 0.0f) {
        self->eye_left -= av1_g_0043f9bc[0];
        if (self->eye_left < 0.0f) self->eye_left = 0.0f;
        share = 1.0f - self->eye_left / self->eye_time;
        if (av1_fn_002278e0(&self->eye_path)) {
            if (av1_fn_00227628(&self->eye_curve)) {
                share = av1_fn_00227638(&self->eye_curve, self->eye_time - self->eye_left) * 0.01f;
            }
            av1_fn_002278f0(&self->eye_path, &self->eye, 0, share);
        } else {
            self->eye = av1_fn_00227d88(&self->eye_start, &self->eye_end, share);
        }
    }
    if (self->target_left > 0.0f) {
        self->target_left -= av1_g_0043f9bc[0];
        if (self->target_left < 0.0f) self->target_left = 0.0f;
        share = 1.0f - self->target_left / self->target_time;
        if (av1_fn_002278e0(&self->target_path)) {
            if (av1_fn_00227628(&self->target_curve)) {
                share = av1_fn_00227638(&self->target_curve, self->eye_time - self->eye_left) * 0.01f;
            }
            av1_fn_002278f0(&self->target_path, &self->target, 0, share);
        } else {
            self->target = av1_fn_00227d88(&self->target_start, &self->target_end, share);
        }
    }
    av1_fn_002269d0(&self->eye, &self->target, &up, view);
}
