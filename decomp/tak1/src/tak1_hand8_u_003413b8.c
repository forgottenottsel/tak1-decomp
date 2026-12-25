#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Pair_3413b8 {
    f32 x;
    f32 y;
} Pair_3413b8;

typedef struct Corner_3413b8 {
    f32 x;
    f32 y;
    s32 pad08[6];
} Corner_3413b8;

typedef struct Sprite_3413b8 {
    s32 pad00[7];
    s32 pixels_w;             /* 0x1c */
    s32 pixels_h;             /* 0x20 */
    s32 pad24[2];
    f32 width;                /* 0x2c, 0 = use the pixel size */
    f32 height;               /* 0x30 */
    s32 pad34[15];
    Corner_3413b8 corner[4];  /* 0x70 */
    Pair_3413b8 scale[4];     /* 0xf0 */
} Sprite_3413b8;

static __inline__ s32 float_bits(f32 f) {
    return ((union { f32 f; s32 i; }){f}).i;
}

/* (x, y, z) as a vector. */
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* World positions of a sprite's four corners, through the matrix m. */
void func_003413B8(Sprite_3413b8 *s, const f32 *m, ps2_u128 *out) {
    f32 w = s->width;
    f32 h = s->height;
    s32 i;
    if (float_bits(w) == 0) w = (f32)s->pixels_w;
    if (float_bits(h) == 0) h = (f32)s->pixels_h;
    for (i = 0; i < 4; i++) {
        f32 x = s->scale[i].x * w + s->corner[i].x;
        f32 y = s->scale[i].y * h + s->corner[i].y;
        out[i] = vec_make(x * m[0] + y * m[4] + m[12], x * m[1] + y * m[5] + m[13], x * m[2] + y * m[6] + m[14]);
    }
}
