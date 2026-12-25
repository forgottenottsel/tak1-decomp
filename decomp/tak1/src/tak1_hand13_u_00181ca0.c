#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 x, y;            /* 0x00 */
    f32 width;           /* 0x08: of the whole texture part */
    f32 height;          /* 0x0c */
    f32 low, high;       /* 0x10: texture range the bar runs over */
    u8 mirrored;         /* 0x18: the bar grows to the left */
    f32 level;           /* 0x1c: shown now */
    f32 target;          /* 0x20: level to move to */
    s32 texture;         /* 0x24 */
    s32 unk28;
} Bar;                   /* 0x2c */

typedef struct {
    s32 view;
    Bar bars[1];
} Gauge;

typedef struct { f32 u, v; } TexCoord;

extern s32 av1_gp_0042429c;
extern s32 av1_fn_002b2448(s32 view);
extern void av1_fn_002b28c0(s32 texture, s32 mask, s32 offset, s32 prim, const ps2_u128 *corners, const void *coords, s32 colors);

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 smaller(f32 a, f32 b) { f32 r; PS2_FPU_MIN_S(r, a, b); return r; }
static __inline__ f32 larger(f32 a, f32 b) { f32 r; PS2_FPU_MAX_S(r, a, b); return r; }
static __inline__ f32 magnitude(f32 a) { f32 r; PS2_FPU_ABS_S(r, a); return r; }

/* Whether a value is so small that it counts as zero. */
static __inline__ s32 nearly_zero(f32 v, f32 limit) {
    s32 r = 1;
    if (!(magnitude(v) < limit)) r = 0;
    return r;
}

static __inline__ void coord_set(TexCoord *c, f32 u, f32 v) { c->u = u; c->v = v; }

/* Corners and texture coordinates of the filled part of a bar, 22 lines up from its middle, as fractions of the screen. */
static __inline__ f32 bar_shape(const Bar *bar, ps2_u128 *corners) {
    f32 height = 48.0f;
    f32 end = smaller(larger(bar->low + bar->level * (bar->high - bar->low), bar->low), bar->high);
    f32 length = bar->width * end;
    f32 left = bar->x + 6.0f;
    f32 right, top, bottom;
    if (bar->mirrored) right = left - length;
    else right = left + length;
    top = bar->y + height * 0.5f - 22.0f;
    bottom = top + height;
    left *= 1.0f / 512.0f;
    top *= 1.0f / 448.0f;
    right *= 1.0f / 512.0f;
    bottom *= 1.0f / 448.0f;
    corners[0] = vec3(left, top, 0.0f);
    corners[1] = vec3(right, top, 0.0f);
    corners[2] = vec3(right, bottom, 0.0f);
    corners[3] = vec3(left, bottom, 0.0f);
    return end;
}

static __inline__ void draw_quad(s32 texture, const ps2_u128 *corners, const TexCoord *coords) {
    av1_fn_002b28c0(texture, 0x8000, 0x2000, 0x408, corners, coords, 0);
}

/* Constructors of the corner arrays: nothing to do for each element. */
static __inline__ void vectors_init(void) { s32 left; for (left = 3; left != -1; left--) { } }
static __inline__ void coords_init(void) { s32 left; for (left = 3; left != -1; left--) { } }

/* Moves every bar of the gauge towards its target level and draws the ones that move. */
void func_00181CA0(void) {
    Gauge *gauge = (Gauge *)PS2_PTR(av1_gp_0042429c);
    s32 i;
    if (gauge == 0) return;
    av1_fn_002b2448(gauge->view);
    for (i = 0; i < 1; i++) {
        ps2_u128 corners[4];
        TexCoord coords[4];
        f32 rest, distance, end;
        u8 arrived;
        rest = gauge->bars[i].target - gauge->bars[i].level;
        arrived = nearly_zero(rest, 1e-7f);
        if (arrived) continue;
        distance = smaller(0.1f, magnitude(rest));
        if (rest >= 0.0f) gauge->bars[i].level += distance;
        else gauge->bars[i].level -= distance;
        vectors_init();
        coords_init();
        end = bar_shape(&gauge->bars[i], corners);
        coord_set(&coords[0], 0.0f, 0.0f);
        coord_set(&coords[1], end, 0.0f);
        coord_set(&coords[2], end, 1.0f);
        coord_set(&coords[3], 0.0f, 1.0f);
        draw_quad(gauge->bars[i].texture, corners, coords);
    }
}
