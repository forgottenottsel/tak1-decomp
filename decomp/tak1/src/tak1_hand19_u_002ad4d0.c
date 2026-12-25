#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_0021ff30(void); /* time in milliseconds */
extern void av1_fn_002757c8(void);
extern void av1_fn_002b2da0(s32 image);
extern u8 av1_g_004410f8[];
extern f32 av1_g_0043f9bc[]; /* seconds of game time in this frame, 0 when paused */

typedef struct { u8 r, g, b, a; } Color;

/* Which corners of the screen a step of the flash changes. */
typedef struct { u8 on[4]; } Corners;
extern u8 av1_g_00429cb8[];
#define ALL_CORNERS (*(const Corners *)(const void *)av1_g_00429cb8)

/* The flash that covers the whole screen. */
typedef struct {
    u8 pad_00[0x24];
    s32 flags;              /* 0x24 */
    f32 length;             /* 0x28 */
    f32 time;               /* 0x2c */
    Color from;             /* 0x30 */
    Color to;               /* 0x34 */
    s32 image;              /* 0x38 */
    s32 colors;             /* 0x3c */
    u32 updated;            /* 0x40 */
    u8 pausable;            /* 0x44 */
} Flash;

#define FLASH ((Flash *)(void *)av1_g_004410f8)

enum { DIRECTION = 7, RUMBLE = 0x10, FADES_AWAY = 0x40, FINISHED = 0x80, STARTED = 0x100 };

#define BLEND(from, to) ((from) + (s32)(done * (f32)((to) - (from))))

/* Moves the flash on: fades the corners of the screen to the new colour, all at once or one side after the other. */
void func_002AD4D0(void) {
    u32 now = av1_fn_0021ff30();
    f32 seconds = (f32)(now - FLASH->updated) * 0.001f;
    f32 length;
    s32 steps, step;

    FLASH->updated = now;
    if (FLASH->pausable) {
        seconds = av1_g_0043f9bc[0];
        if (seconds == 0.0f) return;
    }
    if (FLASH->flags & STARTED) {
        FLASH->flags &= ~STARTED;
        seconds = 0.0f;
    }
    FLASH->time += seconds;
    length = FLASH->length;
    steps = 1;
    if (FLASH->flags & DIRECTION) {
        steps = 2;
        length *= 0.5f;
    }
    for (step = 0; step < steps; step++) {
        f32 done = FLASH->time / length;
        Color color;
        Corners corners;
        u8 alpha;
        s32 i;

        if (step == 1) done -= 1.0f;
        PS2_FPU_MAX_S(done, done, 0.0f);
        PS2_FPU_MIN_S(done, done, 1.0f);
        color.r = BLEND(FLASH->from.r, FLASH->to.r);
        color.g = BLEND(FLASH->from.g, FLASH->to.g);
        color.b = BLEND(FLASH->from.b, FLASH->to.b);
        alpha = (u8)(s32)(done * 128.0f);
        if (FLASH->flags & FADES_AWAY) alpha = 128 - alpha;
        corners = ALL_CORNERS;
        switch (FLASH->flags & DIRECTION) {
        case 1:
            if (step == 0) {
                corners.on[3] = 0;
                corners.on[2] = 0;
            } else {
                corners.on[1] = 0;
                corners.on[0] = 0;
            }
            break;
        case 2:
            if (step == 0) {
                corners.on[1] = 0;
                corners.on[0] = 0;
            } else {
                corners.on[3] = 0;
                corners.on[2] = 0;
            }
            break;
        case 4:
            if (step == 0) {
                corners.on[3] = 0;
                corners.on[0] = 0;
            } else {
                corners.on[2] = 0;
                corners.on[1] = 0;
            }
            break;
        case 3:
            if (step == 0) {
                corners.on[2] = 0;
                corners.on[1] = 0;
            } else {
                corners.on[3] = 0;
                corners.on[0] = 0;
            }
            break;
        }
        color.a = alpha;
        for (i = 0; i < 4; i++) {
            if (corners.on[i]) ((Color *)PS2_PTR(FLASH->colors))[i] = color;
        }
    }
    if (FLASH->time >= FLASH->length) {
        FLASH->length = 0.0f;
        if (FLASH->flags & RUMBLE) av1_fn_002757c8();
        if (FLASH->flags & FADES_AWAY) {
            av1_fn_002b2da0(FLASH->image);
            FLASH->image = 0;
            FLASH->colors = 0;
        } else {
            FLASH->flags |= FINISHED;
        }
    }
}
