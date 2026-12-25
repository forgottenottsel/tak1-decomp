#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

struct Bar {
    f32 x, y;            /* 0x00 */
    f32 width;           /* 0x08: of the whole texture part */
    f32 height;          /* 0x0c */
    f32 low, high;       /* 0x10: texture range the bar runs over */
    u8 mirrored;         /* 0x18: the bar grows to the left */
    f32 level;           /* 0x1c: shown now */
    f32 target;          /* 0x20: level to move to */
    s32 fill;            /* 0x24 */
    s32 frame;           /* 0x28 */
};

struct Gauge {
    s32 view;
    Bar bars[1];
    Gauge() {
        view = 0;
        bars[0].x = 160.0f;
        bars[0].y = 360.0f;
        bars[0].width = 192.0f;
        bars[0].height = 48.0f;
        bars[0].low = 0.0859375f;
        bars[0].high = 0.9140625f;
        bars[0].level = 1.0f;
        bars[0].target = 1.0f;
        bars[0].mirrored = 0;
        bars[0].fill = 0;
        bars[0].frame = 0;
    }
};

struct Corner {
    ps2_u128 at;
    Corner() {}
};
struct TexCoord {
    f32 u, v;
    TexCoord() {}
};

extern "C" {
extern s32 av1_gp_0042429c;
extern const char av1_g_003f32c0[]; /* the gauge's texture file */
extern void av1_fn_0021d2b8(void *memory);
extern s32 av1_fn_0028c110(const char *name, s32 a, s32 b);
extern s32 av1_fn_002b2448(s32 view);
extern s32 av1_fn_002b2640(s32 layer, s32 mask, s32 offset, s32 prim, const void *corners, const void *coords, s32 colors, u32 colour);
extern s32 av1_fn_002b2c58(s32 quad, s32 alpha);
extern void av1_fn_002b2da0(s32 quad);
}

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 smaller(f32 a, f32 b) { f32 r; PS2_FPU_MIN_S(r, a, b); return r; }
static __inline__ f32 larger(f32 a, f32 b) { f32 r; PS2_FPU_MAX_S(r, a, b); return r; }
static __inline__ void coord_set(TexCoord *c, f32 u, f32 v) { c->u = u; c->v = v; }

/* Corners and texture coordinates of the filled part of a bar, 22 lines up from its middle, as fractions of the screen. */
static __inline__ f32 bar_shape(const Bar *bar, Corner *corners) {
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
    corners[0].at = vec3(left, top, 0.0f);
    corners[1].at = vec3(right, top, 0.0f);
    corners[2].at = vec3(right, bottom, 0.0f);
    corners[3].at = vec3(left, bottom, 0.0f);
    return end;
}

/* Corners of the whole frame of a bar. */
static __inline__ void frame_shape(const Bar *bar, Corner *corners) {
    f32 width = bar->width;
    f32 left = bar->x;
    f32 right, top, bottom;
    if (bar->mirrored) right = left - width;
    else right = left + width;
    top = bar->y;
    bottom = top + bar->height;
    left *= 1.0f / 512.0f;
    top *= 1.0f / 448.0f;
    right *= 1.0f / 512.0f;
    bottom *= 1.0f / 448.0f;
    corners[0].at = vec3(left, top, 0.0f);
    corners[1].at = vec3(right, top, 0.0f);
    corners[2].at = vec3(right, bottom, 0.0f);
    corners[3].at = vec3(left, bottom, 0.0f);
}

static __inline__ s32 make_quad(s32 layer, s32 offset, const Corner *corners, const TexCoord *coords) {
    return av1_fn_002b2640(layer, 0x8000, offset, 0x408, corners, coords, 0, 0xffffffffU);
}

static __inline__ void gauge_free(Gauge *gauge) {
    s32 i;
    for (i = 0; i < 1; i++) {
        av1_fn_002b2da0(gauge->bars[i].fill);
        av1_fn_002b2da0(gauge->bars[i].frame);
        gauge->bars[i].fill = 0;
        gauge->bars[i].frame = 0;
    }
    av1_fn_0021d2b8(gauge);
}

/* Makes the plant health gauge anew: a full bar and its frame, drawn from one texture. */
extern "C" void func_00181810(void) {
    Gauge *gauge;
    s32 view, i;
    if (av1_gp_0042429c != 0) gauge_free((Gauge *)PS2_PTR(av1_gp_0042429c));
    av1_gp_0042429c = PS2_ADDR(PS2_NEW Gauge);
    view = av1_fn_0028c110(av1_g_003f32c0, 0, 0);
    gauge = (Gauge *)PS2_PTR(av1_gp_0042429c);
    gauge->view = view;
    av1_fn_002b2448(view);
    for (i = 0; i < 1; i++) {
        Corner corners[4];
        TexCoord coords[4];
        f32 end;
        end = bar_shape(&gauge->bars[i], corners);
        coord_set(&coords[0], 0.0f, 0.0f);
        coord_set(&coords[1], end, 0.0f);
        coord_set(&coords[2], end, 1.0f);
        coord_set(&coords[3], 0.0f, 1.0f);
        gauge->bars[i].fill = make_quad(1, 0x2000, corners, coords);
        frame_shape(&gauge->bars[i], corners);
        coord_set(&coords[0], 0.0f, 0.0f);
        coord_set(&coords[1], 1.0f, 0.0f);
        coord_set(&coords[2], 1.0f, 1.0f);
        coord_set(&coords[3], 0.0f, 1.0f);
        gauge->bars[i].frame = make_quad(0, 0x2001, corners, coords);
        av1_fn_002b2c58(gauge->bars[i].fill, 0x7f);
    }
}
