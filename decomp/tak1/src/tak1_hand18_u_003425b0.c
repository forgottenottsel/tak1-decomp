#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A virtual function, as the game's compiler stores it. */
typedef struct { s16 this_offset; s16 index; s32 function; } Method;

typedef struct { f32 u, v; } TexCoord;
typedef struct { TexCoord corner[4]; } TexCoords;
typedef struct { u8 red, green, blue, alpha; } Color;

/* Where the four corners of an image are kept. */
typedef struct {
    s32 positions;      /* ps2_u128 * */
    s32 coords;         /* TexCoords * */
    s32 colors;         /* Color * */
} Corners;

typedef struct {
    u8 pad000[0x14];
    s32 bank;           /* 0x014 */
    u8 pad018[0x100];
    u8 has_shadow;      /* 0x118 */
    u8 shadow_alpha;
    s8 shadow_x;
    s8 shadow_y;
    u8 pad11c[0x58];
    s32 images;         /* 0x174: s32 * */
    u8 pad178[4];
    s32 shadows;        /* 0x17c: s32 * */
    s32 shadow_count;   /* 0x180 */
    u8 pad184[0x1c];
    s32 methods;        /* 0x1a0 */
} Widget;

enum { FREE_SHADOW = 92, MAKE_SHADOW = 91 };

extern f32 av1_fn_0033f728(void); /* width of the screen */
extern f32 av1_fn_0033f760(void); /* height of the screen */
extern s32 av1_fn_002b2448(s32 bank);
extern s32 av1_fn_002b2aa8(s32 image, s32 part, void *positions, void *coords, void *colors);
extern s32 av1_fn_002b2bb8(s32 image, u16 order);
extern s32 av1_fn_002b2bf0(s32 image);
extern void av1_fn_002b2c90(s32 image);

#define IMAGES(self) ((s32 *)PS2_PTR((self)->images))
#define SHADOWS(self) ((s32 *)PS2_PTR((self)->shadows))
#define POSITIONS(corners) ((ps2_u128 *)PS2_PTR((corners).positions))
#define METHOD(self, i) (((const Method *)PS2_PTR((self)->methods))[i])
#define CALL(ret, self, i) PS2_CALLFN(ret, (void *), METHOD(self, i).function)((u8 *)(self) + METHOD(self, i).this_offset)

static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 add_x(f32 x, ps2_u128 v) {
    ps2_u128 sum;
    f32 r;
    PS2_VU0J_QMTC2(sum, x);
    PS2_VU0J_VBCK(add, x, x, sum, v, sum);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
static __inline__ f32 add_y(f32 y, ps2_u128 v) {
    ps2_u128 sum;
    f32 r;
    PS2_VU0J_QMTC2(sum, y);
    PS2_VU0J_VBCK(add, y, x, sum, sum, v);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}

/* Makes the shadow images of a widget follow its images: same picture, moved a little, more transparent and drawn just behind. */
void func_003425B0(Widget *self) {
    f32 x_scale, y_scale;
    s32 i, j;

    if (!self->has_shadow) {
        CALL(void, self, FREE_SHADOW);
        return;
    }
    if (self->shadows == 0) {
        CALL(s32, self, MAKE_SHADOW);
        if (self->shadows == 0) return;
    }
    x_scale = 1.0f / av1_fn_0033f728();
    y_scale = 1.0f / av1_fn_0033f760();
    av1_fn_002b2448(self->bank);
    for (i = 0; i < self->shadow_count; i++) {
        if (IMAGES(self)[i] != 0 && SHADOWS(self)[i] != 0) {
            Corners from, to;
            av1_fn_002b2aa8(IMAGES(self)[i], 0, &from.positions, &from.coords, &from.colors);
            av1_fn_002b2aa8(SHADOWS(self)[i], 0, &to.positions, &to.coords, &to.colors);
            *(TexCoords *)PS2_PTR(to.coords) = *(const TexCoords *)PS2_PTR(from.coords);
            for (j = 0; j < 4; j++) {
                f32 x = add_x(self->shadow_x * x_scale, POSITIONS(from)[j]);
                f32 z = lane_z(POSITIONS(from)[j]);
                f32 y = add_y(self->shadow_y * y_scale, POSITIONS(from)[j]);
                POSITIONS(to)[j] = vector(x, y, z);
                ((Color *)PS2_PTR(to.colors))[j].alpha = ((const Color *)PS2_PTR(from.colors))[j].alpha * self->shadow_alpha / 255;
            }
            av1_fn_002b2bb8(SHADOWS(self)[i], av1_fn_002b2bf0(IMAGES(self)[i]) - 1);
            av1_fn_002b2c90(SHADOWS(self)[i]);
        }
    }
}
