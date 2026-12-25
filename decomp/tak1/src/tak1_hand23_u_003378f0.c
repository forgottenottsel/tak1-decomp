#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A virtual function, as the game's compiler stores it. */
typedef struct { s16 this_offset; s16 index; s32 function; } Method;

typedef struct {
    u8 pad000[0x2c];
    f32 width;          /* 0x02c */
    f32 height;         /* 0x030 */
    u8 pad034[4];
    f32 color[4];       /* 0x038 */
    u8 pad048[0x158];
    s32 methods;        /* 0x1a0 */
    u8 pad1a4[0xc];
} Widget;

typedef struct { Widget base; u8 pad1b0[0x50]; } Label;
typedef struct { u8 pad00[0x2c]; s32 methods; } Animation;

enum { ENTRIES = 18 };

typedef struct {
    u8 pad000[0x10];
    s32 methods;                /* 0x010 */
    u8 pad014[0xbc];
    Widget panel;               /* 0x0d0 */
    s32 icons[ENTRIES];         /* 0x280: Widget * */
    s32 bars[ENTRIES];          /* 0x2c8: Widget * */
    s32 ends[ENTRIES];          /* 0x310: Widget * */
    s32 labels[ENTRIES];        /* 0x358: Label * */
    Animation pulse;            /* 0x3a0 */
    s32 appear[ENTRIES];        /* 0x3d0: Animation * */
    s32 flash[ENTRIES];         /* 0x418: Animation * */
    u8 pad460[0x10];
    s32 texture;                /* 0x470 */
} List;

extern void *av1_fn_0021d158(s32 size);
extern void *av1_fn_0033f410(void *widget);
extern void av1_fn_0033f518(void *widget, void *parent);
extern void av1_fn_00340248(void *widget, f32 x, f32 y);
extern void av1_fn_003403f0(void *widget, s32 flags);
extern void *av1_fn_00343a58(void *label);
extern void *av1_fn_00334288(void *animation);
extern void av1_fn_00334750(void *animation, f32 time, f32 value);
extern void av1_fn_003347a8(void *animation, f32 from, f32 to, f32 value);
extern void av1_fn_00334bb8(void *animation, s32 repeat);
extern const f32 av1_g_0042b860; /* degrees to radians */

#define WIDGET(p) ((Widget *)PS2_PTR(p))
#define ANIMATION(p) ((Animation *)PS2_PTR(p))
#define CALL(ret, args, object, i) PS2_CALLFN(ret, args, ((const Method *)PS2_PTR((object)->methods))[i].function)((u8 *)(object) + ((const Method *)PS2_PTR((object)->methods))[i].this_offset

#define set_texture(w, image, left, top, right, bottom) CALL(s32, (void *, s32, s32, s32, s32, s32), w, 2), image, left, top, right, bottom)
#define set_size(w, width, height) CALL(void, (void *, f32, f32), w, 16), width, height)
#define set_place(w, x, y) CALL(void, (void *, f32, f32), w, 20), x, y)
#define set_background(w, red, green, blue, alpha) CALL(void, (void *, f32, f32, f32, f32), w, 32), red, green, blue, alpha)
#define set_color(w, red, green, blue, alpha) CALL(void, (void *, s32, s32, s32, s32), w, 33), red, green, blue, alpha)
/* Moves one corner of the picture: 0 and 1 are the upper ones, 2 and 3 the lower ones. */
#define move_corner(w, corner, x, y) CALL(void, (void *, s32, f32, f32), w, 42), corner, x, y)
#define set_text_height(w, height) CALL(s32, (void *, f32), w, 117), height)
#define animate(a, value) CALL(void, (void *, f32 *), a, 4), value)
#define add_key(a, time, value) CALL(void, (void *, f32, f32), a, 11), time, value)
#define add_keys(a, from, to, value) CALL(void, (void *, f32, f32, f32), a, 12), from, to, value)

static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
/* The entries lie on part of a circle: its angle at a height of the page. */
static __inline__ f32 angle_at(f32 y, f32 arc, f32 height, f32 start) { return (y * arc / height + start) * av1_g_0042b860; }

/* Builds the 18 entries of the list, slanted to follow a curve, and the animations that bring them in one after another. */
void func_003378F0(List *self) {
    f32 height = 384.0f, start = 180.0f, arc = 135.0f, row = 22.0f, radius = 35.0f;
    f32 y = 0.0f, delay = 0.0f;
    s32 i;

    av1_fn_003403f0(&self->panel, 0xc000);
    av1_fn_00340248(&self->panel, 30.0f, 30.0f);
    for (i = 0; i < ENTRIES; i++) {
        f32 upper_angle = angle_at(y, arc, height, start), lower_angle = angle_at(y + row, arc, height, start);
        f32 upper = sine(upper_angle) * radius;
        f32 lower = sine(lower_angle) * radius;
        f32 widest = upper;
        if (widest < lower) widest = lower;

        if (self->icons[i] == 0) self->icons[i] = PS2_ADDR(av1_fn_0033f410(av1_fn_0021d158(sizeof(Widget))));
        set_texture(WIDGET(self->icons[i]), self->texture, 0, 0, 1, 1);
        set_size(WIDGET(self->icons[i]), 47.0f, 22.0f);
        set_place(WIDGET(self->icons[i]), 0.0f, y);
        move_corner(WIDGET(self->icons[i]), 1, upper, 0.0f);
        move_corner(WIDGET(self->icons[i]), 2, lower, 0.0f);
        set_color(WIDGET(self->icons[i]), 0, 0, 0, 0);
        av1_fn_0033f518(WIDGET(self->icons[i]), &self->panel);

        if (self->bars[i] == 0) self->bars[i] = PS2_ADDR(av1_fn_0033f410(av1_fn_0021d158(sizeof(Widget))));
        set_texture(WIDGET(self->bars[i]), self->texture, 0, 0, 1, 1);
        set_size(WIDGET(self->bars[i]), 192.0f, WIDGET(self->icons[i])->height);
        set_place(WIDGET(self->bars[i]), WIDGET(self->icons[i])->width + 2.0f, 0.0f);
        move_corner(WIDGET(self->bars[i]), 0, upper, 0.0f);
        move_corner(WIDGET(self->bars[i]), 1, upper * 3.0f, 0.0f);
        move_corner(WIDGET(self->bars[i]), 2, lower * 3.0f, 0.0f);
        move_corner(WIDGET(self->bars[i]), 3, lower, 0.0f);
        set_color(WIDGET(self->bars[i]), 0, 0, 0, 64);
        av1_fn_0033f518(WIDGET(self->bars[i]), WIDGET(self->icons[i]));

        if (self->ends[i] == 0) self->ends[i] = PS2_ADDR(av1_fn_0033f410(av1_fn_0021d158(sizeof(Widget))));
        set_texture(WIDGET(self->ends[i]), self->texture, 0, 0, 1, 1);
        set_size(WIDGET(self->ends[i]), 8.0f, 22.0f);
        set_place(WIDGET(self->ends[i]), WIDGET(self->bars[i])->width + 2.0f, 0.0f);
        move_corner(WIDGET(self->ends[i]), 0, upper * 3.0f, 0.0f);
        move_corner(WIDGET(self->ends[i]), 1, upper * 3.0f, 0.0f);
        move_corner(WIDGET(self->ends[i]), 2, lower * 3.0f, 0.0f);
        move_corner(WIDGET(self->ends[i]), 3, lower * 3.0f, 0.0f);
        set_background(WIDGET(self->ends[i]), 0.0f, 0.0f, 0.0f, 1.0f);
        av1_fn_0033f518(WIDGET(self->ends[i]), WIDGET(self->bars[i]));

        if (self->labels[i] == 0) self->labels[i] = PS2_ADDR(av1_fn_00343a58(av1_fn_0021d158(sizeof(Label))));
        set_place(WIDGET(self->labels[i]), widest + 2.0f, 0.0f);
        set_text_height(WIDGET(self->labels[i]), WIDGET(self->bars[i])->height);
        av1_fn_0033f518(WIDGET(self->labels[i]), WIDGET(self->bars[i]));
        y = y + WIDGET(self->icons[i])->height + 2.0f;

        if (self->appear[i] == 0) self->appear[i] = PS2_ADDR(av1_fn_00334288(av1_fn_0021d158(sizeof(Animation))));
        animate(ANIMATION(self->appear[i]), WIDGET(self->icons[i])->color);
        add_key(ANIMATION(self->appear[i]), delay, 0.0f);
        add_key(ANIMATION(self->appear[i]), delay + 0.1f, 1.0f);
        if (self->flash[i] == 0) self->flash[i] = PS2_ADDR(av1_fn_00334288(av1_fn_0021d158(sizeof(Animation))));
        add_keys(ANIMATION(self->flash[i]), 0.0f, 0.2f, 1.0f);
        add_key(ANIMATION(self->flash[i]), 0.4f, 0.0f);
        delay += 0.025f;
    }
    av1_fn_003347a8(&self->pulse, 0.0f, 0.3f, 128.0f);
    av1_fn_003347a8(&self->pulse, 0.4f, 0.7f, 255.0f);
    av1_fn_00334750(&self->pulse, 0.8f, 128.0f);
    av1_fn_00334bb8(&self->pulse, 1);
    CALL(void, (void *), self, 65));
}
