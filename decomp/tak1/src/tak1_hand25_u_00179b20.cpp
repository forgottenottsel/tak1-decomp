#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_new.h"

struct Point {
    ps2_u128 v;
    Point() {}
};
struct TexturePoint {
    f32 u, v;
    TexturePoint() {}
    void set(f32 across, f32 down) { u = across; v = down; }
};

/* One bar on the screen: a filled part, a frame around it and a cap at its end. */
struct Meter {
    f32 x, y;           /* 0x00 */
    f32 width, height;  /* 0x08 */
    f32 low, high;      /* 0x10: where the filled part starts and ends in the picture */
    u8 mirrored;        /* 0x18: grows to the left */
    f32 amount;         /* 0x1c */
    s32 shown;          /* 0x20 */
    s32 fill;           /* 0x24 */
    s32 frame;          /* 0x28 */
    s32 cap;            /* 0x2c */
};

struct Meters {
    s32 texture;        /* 0x00 */
    Meter meters[3];    /* 0x04 */
    s32 icons[4];       /* 0x94 */
    s32 field_a4;
    s32 field_a8;
    Meters() {
        texture = 0;
        meters[0].x = 10.0f;
        meters[0].y = 20.0f;
        meters[0].width = 128.0f;
        meters[0].height = 32.0f;
        meters[0].low = 0.0859375f;
        meters[0].high = 0.9140625f;
        meters[0].mirrored = 0;
        meters[0].amount = 0.0f;
        meters[0].shown = 0;
        meters[0].fill = 0;
        meters[0].frame = 0;
        meters[0].cap = 0;
        meters[1] = meters[0];
        meters[1].x = 512.0f - meters[1].x;
        meters[1].mirrored = 1;
        meters[2] = meters[1];
        meters[2].y += meters[2].height + 8.0f;
        for (s32 i = 0; i < 4; i++) icons[i] = 0;
        field_a4 = 0;
        field_a8 = 0;
    }
};

extern "C" {
extern s32 av1_gp_0042409c; /* the meters */
extern const char av1_g_003f2758[];
extern void av1_fn_0021d2b8(s32 memory);
extern s32 av1_fn_0028c110(const char *name, s32 a, s32 b);
extern void av1_fn_002b2448(s32 texture);
extern s32 av1_fn_002b2640(s32 texture, s32 flags, s32 layer, s32 blend, void *points, void *uvs, s32 a, u32 color);
extern s32 av1_fn_002b2c58(s32 sprite, s32 alpha);
extern void av1_fn_002b2da0(s32 sprite);
void func_00179B20(void);
}

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 larger(f32 a, f32 b) { f32 r; PS2_FPU_MAX_S(r, a, b); return r; }
static __inline__ f32 smaller(f32 a, f32 b) { f32 r; PS2_FPU_MIN_S(r, a, b); return r; }
static __inline__ void set_corners(Point *points, f32 x0, f32 y0, f32 x1, f32 y1) {
    points[0].v = vector(x0, y0, 0.0f);
    points[1].v = vector(x1, y0, 0.0f);
    points[2].v = vector(x1, y1, 0.0f);
    points[3].v = vector(x0, y1, 0.0f);
}
static __inline__ void set_picture(TexturePoint *uvs, f32 width) {
    uvs[0].set(0.0f, 0.0f);
    uvs[1].set(width, 0.0f);
    uvs[2].set(width, 1.0f);
    uvs[3].set(0.0f, 1.0f);
}

/* The filled part of a bar is a strip along its middle. Gives how much of the picture it shows. */
static __inline__ f32 fill_corners(const Meter *meter, Point *points) {
    f32 thickness = 16.0f;
    f32 part = smaller(larger(meter->low + meter->amount * (meter->high - meter->low), meter->low), meter->high);
    f32 x = meter->x;
    f32 length = meter->width * part;
    f32 end = meter->mirrored ? x - length : x + length;
    f32 y = meter->y + thickness * 0.5f;
    f32 bottom = y + thickness;
    x *= 1.0f / 512.0f;
    end *= 1.0f / 512.0f;
    y *= 1.0f / 448.0f;
    bottom *= 1.0f / 448.0f;
    set_corners(points, x, y, end, bottom);
    return part;
}
static __inline__ void frame_corners(const Meter *meter, Point *points) {
    f32 x = meter->x;
    f32 width = meter->width;
    f32 end = meter->mirrored ? x - width : x + width;
    f32 y = meter->y;
    f32 bottom = y + meter->height;
    x *= 1.0f / 512.0f;
    end *= 1.0f / 512.0f;
    y *= 1.0f / 448.0f;
    bottom *= 1.0f / 448.0f;
    set_corners(points, x, y, end, bottom);
}
static __inline__ void cap_corners(const Meter *meter, Point *points) {
    f32 size = 32.0f;
    f32 start = meter->x;
    f32 x = start + (meter->mirrored ? 24.0f - meter->width : meter->width - 24.0f);
    f32 end = meter->mirrored ? x - size : x + size;
    f32 y = meter->y;
    f32 bottom = y + meter->height;
    x *= 1.0f / 512.0f;
    end *= 1.0f / 512.0f;
    y *= 1.0f / 448.0f;
    bottom *= 1.0f / 448.0f;
    set_corners(points, x, y, end, bottom);
}

static __inline__ void remove_meters(void) {
    Meters *old = (Meters *)PS2_PTR(av1_gp_0042409c);
    if (old) {
        for (s32 i = 0; i < 3; i++) {
            av1_fn_002b2da0(old->meters[i].fill);
            av1_fn_002b2da0(old->meters[i].frame);
            av1_fn_002b2da0(old->meters[i].cap);
            old->meters[i].fill = 0;
            old->meters[i].frame = 0;
            old->meters[i].cap = 0;
            for (s32 j = 0; j < 4; j++) {
                if (old->icons[j]) {
                    av1_fn_002b2da0(old->icons[j]);
                    old->icons[j] = 0;
                }
            }
        }
        av1_fn_0021d2b8(PS2_ADDR(old));
    }
}

static __inline__ s32 make_sprite(s32 picture, s32 order, Point *points, TexturePoint *uvs) {
    return av1_fn_002b2640(picture, 0x8000, order, 0x408, points, uvs, 0, 0xffffffffU);
}

/* Makes the three meters, after taking away the ones from before. */
void func_00179B20(void) {
    remove_meters();
    av1_gp_0042409c = PS2_ADDR(PS2_NEW Meters);
    s32 texture = av1_fn_0028c110(av1_g_003f2758, 0, 0);
    Meters *all = (Meters *)PS2_PTR(av1_gp_0042409c);
    all->texture = texture;
    av1_fn_002b2448(texture);
    for (s32 i = 0; i < 3; i++) {
        s32 cap = 0;
        switch (i) {
        case 0: cap = 4; break;
        case 1: cap = 3; break;
        case 2: cap = 2; break;
        }
        Point points[4];
        TexturePoint uvs[4];
        set_picture(uvs, fill_corners(&all->meters[i], points));
        all->meters[i].fill = make_sprite(1, 0x2000, points, uvs);
        frame_corners(&all->meters[i], points);
        set_picture(uvs, 1.0f);
        all->meters[i].frame = make_sprite(0, 0x2001, points, uvs);
        cap_corners(&all->meters[i], points);
        set_picture(uvs, 1.0f);
        all->meters[i].cap = make_sprite(cap, 0x2002, points, uvs);
        av1_fn_002b2c58(all->meters[i].fill, 0);
        av1_fn_002b2c58(all->meters[i].frame, 0x7f);
        av1_fn_002b2c58(all->meters[i].cap, 0x7f);
    }
}
