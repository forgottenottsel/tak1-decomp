#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define DEGREES(x) ((x) * av1_g_0042b860)

static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }

static __inline__ f32 square_root(f32 value) {
    f32 result;

    PS2_FPU_SQRT_S(result, value);
    return result;
}

typedef struct {
    f32 x;
    f32 y;
    u8 pad08[0x18];
} Corner;

typedef struct {
    u32 pad00;
    Corner corner[4]; /* 0x04 */
    u8 pad84[0x18];
} Quad;

typedef struct {
    u8 pad00[0x34];
    f32 centre_x; /* 0x34: 0 is left, 1 is right */
    f32 centre_y; /* 0x38 */
    f32 strength; /* 0x3c */
    f32 waves;    /* 0x40 */
    f32 phase;    /* 0x44 */
} Ripple;

extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2 */
extern f32 av1_g_0042b860; /* degrees to radians */

/* Moves the corners of a picture's pieces: the farther from the centre, the more. */
void func_00345980(Ripple *ripple, s32 count, Quad *quad, f32 left, f32 right, f32 top, f32 bottom) {
    f32 width = right - left;
    f32 height = bottom - top;
    f32 radius = square_root(width * width + height * height) * 0.5f;
    f32 centre_x = left + width * ripple->centre_x;
    f32 centre_y = top + height * ripple->centre_y;
    s32 i;
    s32 k;

    for (i = 0; i < count; i++) {
        for (k = 0; k < 4; k++) {
            f32 x = quad[i].corner[k].x - centre_x;
            f32 y = quad[i].corner[k].y - centre_y;
            f32 distance = square_root(x * x + y * y) / radius;
            f32 angle = av1_fn_0037cdc8(y, x) + DEGREES(x / width) * ripple->waves + DEGREES(ripple->phase);
            f32 across = ripple->strength * 25.0f;
            f32 down = ripple->strength * 50.0f;
            quad[i].corner[k].x = centre_x + x - distance * cosine(angle) * y / height * across;
            quad[i].corner[k].y = centre_y + y - distance * sine(angle) * y / height * down;
        }
    }
}
