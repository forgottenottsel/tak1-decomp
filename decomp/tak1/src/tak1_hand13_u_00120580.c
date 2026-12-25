#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0021d158(s32 size); /* allocates memory */
extern s32 av1_fn_0033f410(void *sprite); /* a sprite's constructor; gives the sprite back */
extern s32 av1_gp_004214cc; /* the texture that holds the sprites */
extern f32 av1_gp_00421540; /* the scale of the bar */
extern s32 av1_g_0042ca70; /* the three arrows */
extern f32 av1_g_0042ca8c; /* how far off the screen everything has slid */
extern s32 av1_g_00434b70[]; /* the parts of the bar */
extern s32 av1_g_00434b90[];

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_000[0x10];
    Method set_image;
    u8 pad_018[0x20];
    Method hide;
    u8 pad_040[0x40];
    Method set_size;
    u8 pad_088[0x18];
    Method set_position;
    u8 pad_0a8[0x18];
    Method set_scale;
    u8 pad_0c8[0x8];
    Method set_angle;
    u8 pad_0d8[0x8];
    Method set_anchor;
    u8 pad_0e8[0x20];
    Method set_colour;
    Method set_packed_colour;
    Method set_alpha;
    u8 pad_120[0x70];
    Method set_layer;
    u8 pad_198[0xf8];
    Method set_tint;
} SpriteVtbl;

typedef struct {
    u8 pad_000[0x1a0];
    s32 vtbl;
    u8 pad_1a4[0xc];
} Sprite;

/* The three arrows are one array, but the compiler was only told about its first element. */
static __inline__ s32 *arrow(s32 which) { return (s32 *)PS2_PTR(PS2_ADDR(&av1_g_0042ca70)) + which; }
static __inline__ Sprite *sprite(s32 address) { return (Sprite *)PS2_PTR(address); }
static __inline__ const SpriteVtbl *vtbl(s32 address) { return (const SpriteVtbl *)PS2_PTR(sprite(address)->vtbl); }

/* Makes the sprites for the arrows and the bar at the side of the screen, all hidden to begin with. */
void func_00120580(void) {
    const Method *method;
    s32 i;
    av1_g_0042ca8c = 300.0f;
    for (i = 0; i < 3; i++) *arrow(i) = 0;
    for (i = 0; i < 8; i++) av1_g_00434b70[i] = 0;
    for (i = 0; i < 10; i++) av1_g_00434b90[i] = 0;
    if (!*arrow(0)) {
        *arrow(0) = av1_fn_0033f410(av1_fn_0021d158(sizeof(Sprite)));
        method = &vtbl(*arrow(0))->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(*arrow(0)) + method->delta, av1_gp_004214cc, 6, 0, 1, 1);
        method = &vtbl(*arrow(0))->set_anchor;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(*arrow(0)) + method->delta, 0.5f, 0.5f);
        method = &vtbl(*arrow(0))->set_position;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(*arrow(0)) + method->delta, av1_g_0042ca8c + 580.0f, 340.0f);
        method = &vtbl(*arrow(0))->set_layer;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(*arrow(0)) + method->delta, 0x2002);
        method = &vtbl(*arrow(0))->set_angle;
        PS2_CALLFN(void, (void *, f32), method->fn)((u8 *)sprite(*arrow(0)) + method->delta, -90.0f);
        method = &vtbl(*arrow(0))->hide;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)sprite(*arrow(0)) + method->delta);
    }
    if (!*arrow(1)) {
        *arrow(1) = av1_fn_0033f410(av1_fn_0021d158(sizeof(Sprite)));
        method = &vtbl(*arrow(1))->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(*arrow(1)) + method->delta, av1_gp_004214cc, 7, 0, 1, 1);
        method = &vtbl(*arrow(1))->set_anchor;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(*arrow(1)) + method->delta, 0.5f, 0.5f);
        method = &vtbl(*arrow(1))->set_position;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(*arrow(1)) + method->delta, av1_g_0042ca8c + 580.0f, 340.0f);
        method = &vtbl(*arrow(1))->set_layer;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(*arrow(1)) + method->delta, 0x2001);
        method = &vtbl(*arrow(1))->set_tint;
        PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)sprite(*arrow(1)) + method->delta, 0.0f, 0.0f, 0.0f, 1.0f);
        method = &vtbl(*arrow(1))->set_angle;
        PS2_CALLFN(void, (void *, f32), method->fn)((u8 *)sprite(*arrow(1)) + method->delta, -90.0f);
        method = &vtbl(*arrow(1))->set_alpha;
        PS2_CALLFN(void, (void *, f32), method->fn)((u8 *)sprite(*arrow(1)) + method->delta, 0.3f);
        method = &vtbl(*arrow(1))->hide;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)sprite(*arrow(1)) + method->delta);
    }
    if (!*arrow(2)) {
        *arrow(2) = av1_fn_0033f410(av1_fn_0021d158(sizeof(Sprite)));
        method = &vtbl(*arrow(2))->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(*arrow(2)) + method->delta, av1_gp_004214cc, 8, 0, 1, 1);
        method = &vtbl(*arrow(2))->set_anchor;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(*arrow(2)) + method->delta, 0.5f, 0.5f);
        method = &vtbl(*arrow(2))->set_position;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(*arrow(2)) + method->delta, av1_g_0042ca8c + 580.0f, 340.0f);
        method = &vtbl(*arrow(2))->set_layer;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(*arrow(2)) + method->delta, 0x2000);
        method = &vtbl(*arrow(2))->set_tint;
        PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)sprite(*arrow(2)) + method->delta, 0.0f, 0.0f, 0.0f, 1.0f);
        method = &vtbl(*arrow(2))->set_angle;
        PS2_CALLFN(void, (void *, f32), method->fn)((u8 *)sprite(*arrow(2)) + method->delta, -90.0f);
        method = &vtbl(*arrow(2))->hide;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)sprite(*arrow(2)) + method->delta);
    }
    if (!av1_g_00434b70[0]) {
        av1_g_00434b70[0] = av1_fn_0033f410(av1_fn_0021d158(sizeof(Sprite)));
        method = &vtbl(av1_g_00434b70[0])->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b70[0]) + method->delta, av1_gp_004214cc, 0, 0, 1, 1);
        method = &vtbl(av1_g_00434b70[0])->set_anchor;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[0]) + method->delta, 0.0f, 0.0f);
        method = &vtbl(av1_g_00434b70[0])->set_position;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[0]) + method->delta, 15.0f - av1_g_0042ca8c, 140.0f);
        method = &vtbl(av1_g_00434b70[0])->set_layer;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(av1_g_00434b70[0]) + method->delta, 0x2002);
        method = &vtbl(av1_g_00434b70[0])->set_scale;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[0]) + method->delta, av1_gp_00421540, av1_gp_00421540);
        method = &vtbl(av1_g_00434b70[0])->hide;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)sprite(av1_g_00434b70[0]) + method->delta);
    }
    if (!av1_g_00434b70[1]) {
        av1_g_00434b70[1] = av1_fn_0033f410(av1_fn_0021d158(sizeof(Sprite)));
        method = &vtbl(av1_g_00434b70[1])->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b70[1]) + method->delta, av1_gp_004214cc, 1, 0, 1, 1);
        method = &vtbl(av1_g_00434b70[1])->set_anchor;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[1]) + method->delta, 0.0f, 0.0f);
        method = &vtbl(av1_g_00434b70[1])->set_position;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[1]) + method->delta, 15.0f - av1_g_0042ca8c, av1_gp_00421540 * 256.0f + 140.0f);
        method = &vtbl(av1_g_00434b70[1])->set_layer;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(av1_g_00434b70[1]) + method->delta, 0x2002);
        method = &vtbl(av1_g_00434b70[1])->set_scale;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[1]) + method->delta, av1_gp_00421540, av1_gp_00421540);
        method = &vtbl(av1_g_00434b70[1])->hide;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)sprite(av1_g_00434b70[1]) + method->delta);
    }
    if (!av1_g_00434b70[2]) {
        av1_g_00434b70[2] = av1_fn_0033f410(av1_fn_0021d158(sizeof(Sprite)));
        method = &vtbl(av1_g_00434b70[2])->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b70[2]) + method->delta, av1_gp_004214cc, 0x12345678, 0, 1, 1);
        method = &vtbl(av1_g_00434b70[2])->set_anchor;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[2]) + method->delta, 0.0f, 0.0f);
        method = &vtbl(av1_g_00434b70[2])->set_position;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[2]) + method->delta, 15.0f - av1_g_0042ca8c + av1_gp_00421540 * 30.0f, av1_gp_00421540 * 20.0f + 140.0f);
        method = &vtbl(av1_g_00434b70[2])->set_layer;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(av1_g_00434b70[2]) + method->delta, 0x2001);
        method = &vtbl(av1_g_00434b70[2])->set_colour;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b70[2]) + method->delta, 0x40, 0x40, 0x40, 0x80);
        method = &vtbl(av1_g_00434b70[2])->set_scale;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[2]) + method->delta, av1_gp_00421540, av1_gp_00421540);
        method = &vtbl(av1_g_00434b70[2])->set_size;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[2]) + method->delta, 170.0f, 210.0f);
        method = &vtbl(av1_g_00434b70[2])->hide;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)sprite(av1_g_00434b70[2]) + method->delta);
    }
    if (!av1_g_00434b70[3]) {
        av1_g_00434b70[3] = av1_fn_0033f410(av1_fn_0021d158(sizeof(Sprite)));
        method = &vtbl(av1_g_00434b70[3])->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b70[3]) + method->delta, av1_gp_004214cc, 0x12345678, 0, 1, 1);
        method = &vtbl(av1_g_00434b70[3])->set_anchor;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[3]) + method->delta, 0.0f, 0.0f);
        method = &vtbl(av1_g_00434b70[3])->set_position;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[3]) + method->delta, 15.0f - av1_g_0042ca8c + av1_gp_00421540 * 30.0f, av1_gp_00421540 * 230.0f + 140.0f);
        method = &vtbl(av1_g_00434b70[3])->set_layer;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(av1_g_00434b70[3]) + method->delta, 0x2000);
        method = &vtbl(av1_g_00434b70[3])->set_colour;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b70[3]) + method->delta, 0xff, 0xff, 0xff, 0xc0);
        method = &vtbl(av1_g_00434b70[3])->set_scale;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[3]) + method->delta, av1_gp_00421540, av1_gp_00421540);
        method = &vtbl(av1_g_00434b70[3])->set_size;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[3]) + method->delta, 170.0f, 2.0f);
        method = &vtbl(av1_g_00434b70[3])->hide;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)sprite(av1_g_00434b70[3]) + method->delta);
    }
    if (!av1_g_00434b70[4]) {
        av1_g_00434b70[4] = av1_fn_0033f410(av1_fn_0021d158(sizeof(Sprite)));
        method = &vtbl(av1_g_00434b70[4])->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b70[4]) + method->delta, av1_gp_004214cc, 0x12345678, 0, 1, 1);
        method = &vtbl(av1_g_00434b70[4])->set_anchor;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[4]) + method->delta, 0.0f, 0.0f);
        method = &vtbl(av1_g_00434b70[4])->set_position;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[4]) + method->delta, 15.0f - av1_g_0042ca8c + av1_gp_00421540 * 30.0f, av1_gp_00421540 * 232.0f + 140.0f);
        method = &vtbl(av1_g_00434b70[4])->set_layer;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(av1_g_00434b70[4]) + method->delta, 0x2000);
        method = &vtbl(av1_g_00434b70[4])->set_packed_colour;
        PS2_CALLFN(void, (void *, u32), method->fn)((u8 *)sprite(av1_g_00434b70[4]) + method->delta, 0x20606080);
        method = &vtbl(av1_g_00434b70[4])->set_scale;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[4]) + method->delta, av1_gp_00421540, av1_gp_00421540);
        method = &vtbl(av1_g_00434b70[4])->set_size;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[4]) + method->delta, 170.0f, 98.0f);
        method = &vtbl(av1_g_00434b70[4])->hide;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)sprite(av1_g_00434b70[4]) + method->delta);
    }
    if (!av1_g_00434b70[5]) {
        av1_g_00434b70[5] = av1_fn_0033f410(av1_fn_0021d158(sizeof(Sprite)));
        method = &vtbl(av1_g_00434b70[5])->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b70[5]) + method->delta, av1_gp_004214cc, 0x12345678, 0, 1, 1);
        method = &vtbl(av1_g_00434b70[5])->set_anchor;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[5]) + method->delta, 0.0f, 0.0f);
        method = &vtbl(av1_g_00434b70[5])->set_position;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[5]) + method->delta, 15.0f - av1_g_0042ca8c + av1_gp_00421540 * 30.0f, av1_gp_00421540 * 330.0f + 140.0f);
        method = &vtbl(av1_g_00434b70[5])->set_layer;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(av1_g_00434b70[5]) + method->delta, 0x2000);
        method = &vtbl(av1_g_00434b70[5])->set_colour;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b70[5]) + method->delta, 0xff, 0xff, 0xff, 0xc0);
        method = &vtbl(av1_g_00434b70[5])->set_scale;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[5]) + method->delta, av1_gp_00421540, av1_gp_00421540);
        method = &vtbl(av1_g_00434b70[5])->set_size;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[5]) + method->delta, 170.0f, 2.0f);
        method = &vtbl(av1_g_00434b70[5])->hide;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)sprite(av1_g_00434b70[5]) + method->delta);
    }
    if (!av1_g_00434b70[6]) {
        av1_g_00434b70[6] = av1_fn_0033f410(av1_fn_0021d158(sizeof(Sprite)));
        method = &vtbl(av1_g_00434b70[6])->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b70[6]) + method->delta, av1_gp_004214cc, 0x12345678, 0, 1, 1);
        method = &vtbl(av1_g_00434b70[6])->set_anchor;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[6]) + method->delta, 0.0f, 0.0f);
        method = &vtbl(av1_g_00434b70[6])->set_position;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[6]) + method->delta, 15.0f - av1_g_0042ca8c + av1_gp_00421540 * 30.0f, av1_gp_00421540 * 332.0f + 140.0f);
        method = &vtbl(av1_g_00434b70[6])->set_layer;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(av1_g_00434b70[6]) + method->delta, 0x2000);
        method = &vtbl(av1_g_00434b70[6])->set_colour;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b70[6]) + method->delta, 0x40, 0x40, 0x40, 0x80);
        method = &vtbl(av1_g_00434b70[6])->set_scale;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[6]) + method->delta, av1_gp_00421540, av1_gp_00421540);
        method = &vtbl(av1_g_00434b70[6])->set_size;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b70[6]) + method->delta, 170.0f, 68.0f);
        method = &vtbl(av1_g_00434b70[6])->hide;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)sprite(av1_g_00434b70[6]) + method->delta);
    }
}
