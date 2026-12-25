#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y; } Vec2;
typedef struct { u8 r, g, b, a; } Color;
typedef struct { s32 texture; } Sprite;

/* Texture coordinates of the corners of a whole texture. */
extern const u8 av1_g_00437738[];
extern s32 av1_fn_002b2c90(s32 texture);
extern void av1_fn_002b28c0(s32 texture, s32 mask, s32 offset, s32 prim, const ps2_u128 *corners, const void *coords, const void *colors);

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Constructors of the corner arrays: nothing to do for each element. */
static __inline__ void colors_init(void) { s32 left; for (left = 3; left != -1; left--) { } }
static __inline__ void coords_init(void) { s32 left; for (left = 3; left != -1; left--) { } }

/* Corners of a rectangle around a point, and half its size. Its height is given as a share of its width. */
static __inline__ void corners_set(ps2_u128 *corners, Vec2 *size, f32 x, f32 y, f32 width, f32 aspect) {
    f32 left, top, right, bottom;
    size->x = width * 0.5f;
    size->y = width * (aspect * 0.5f);
    left = x - size->x;
    top = y - size->y;
    right = x + size->x;
    bottom = y + size->y;
    corners[0] = vec3(left, top, 0.0f);
    corners[1] = vec3(right, top, 0.0f);
    corners[2] = vec3(right, bottom, 0.0f);
    corners[3] = vec3(left, bottom, 0.0f);
}

/* A texture coordinate turned around the middle of the texture; (u, v) moves the result back into place. */
static __inline__ void coord_rotate(Vec2 *to, const Vec2 *from, f32 s, f32 c, f32 u, f32 v, f32 middle) {
    f32 x = c * from->x - s * from->y + u + middle;
    f32 y = s * from->x + c * from->y + v + middle;
    to->x = x;
    to->y = y;
}

/* Sine and cosine of an angle; `turn` gets both as the VU program delivers them. */
static __inline__ void sine_cosine(f32 angle, f32 *turn, f32 *sine, f32 *cosine) {
    f32 s, c;
    PS2_VU0J_MICRO2(s, c, 0xd0, angle);
    turn[0] = s;
    turn[1] = c;
    *sine = turn[0];
    *cosine = turn[1];
}

/* Draws a sprite in one colour around a point, turned by an angle. */
void func_0026C6E0(Sprite *self, const Color *color, f32 x, f32 y, f32 width, f32 aspect, f32 angle) {
    ps2_u128 corners[4];
    Vec2 half;
    Vec2 coords[4];
    f32 turn[2];
    Color colors[4];
    av1_fn_002b2c90(self->texture);
    colors_init();
    corners_set(corners, &half, x, y, width, aspect);
    coords_init();
    if (angle != 0.0f) {
        f32 s, c, u, v;
        u32 i;
        sine_cosine(angle, turn, &s, &c);
        u = s * 0.5f - c * 0.5f;
        v = -(s * 0.5f + c * 0.5f);
        for (i = 0; i < 4; i++) {
            coord_rotate(&coords[i], &((const Vec2 *)(const void *)av1_g_00437738)[i], s, c, u, v, 0.5f);
        }
    }
    colors[0] = *color;
    colors[1] = *color;
    colors[2] = *color;
    colors[3] = *color;
    av1_fn_002b28c0(self->texture, 0x45, 0x8000, 0x120, corners, angle != 0.0f ? coords : 0, colors);
}
