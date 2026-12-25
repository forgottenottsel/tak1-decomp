#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001238f8(void *saved, const void *name); /* a number in the saved game */
extern s32 av1_fn_00123dd0(void *saved, const void *name); /* how many things of a kind were found */
extern void av1_fn_00334750(void *fade, f32 time, f32 level);
extern void av1_fn_00334980(void *fade);
extern void av1_fn_00335e80(void *help, u8 a1);
extern void av1_fn_00335e88(void *help, s32 which, const void *text, s32 texture, s32 frame);
extern void av1_fn_00336040(void *help, f32 a1, f32 a2, f32 a3);
extern void av1_fn_003361e0(void *help, s32 which, f32 a2, f32 a3);
extern void av1_fn_00336208(void *help, s32 which, f32 a2);
extern void av1_fn_00336258(void *help, s32 which, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_00336280(void *help, s32 which, f32 x, f32 y);
extern void av1_fn_003362c0(void *help, s32 which, f32 x, f32 y);
extern void av1_fn_0033ebb8(void *page, s32 a1);
extern f32 av1_fn_0033f728(void); /* the width of the screen */
extern f32 av1_fn_0033f760(void); /* the height of the screen */
extern void av1_fn_0033f838(void *sprite, s32 texture, s32 frame, s32 a3, s32 a4, s32 a5);
extern void av1_fn_00340270(void *part, f32 x, f32 y);
extern void av1_fn_003402f0(void *part, f32 x, f32 y);
extern void av1_fn_00340328(void *part); /* hides a part */
extern void av1_fn_00340348(void *part, f32 width, f32 height);
extern void av1_fn_003403f0(void *part, s32 layer);
extern void av1_fn_003404c8(void *part, f32 r, f32 g, f32 b, f32 a); /* colours a part */
extern void av1_fn_003408b8(void *part, s32 corner, s32 r, s32 g, s32 b, s32 a);
extern void av1_fn_00340f10(void *part);
extern f32 av1_fn_00341120(const void *part); /* a part's width */
extern const void *av1_fn_00343040(const void *format, ...); /* makes a text */
extern s32 av1_fn_003811d0(const void *a, const void *b); /* compares two texts */
extern s32 av1_gp_00421628; /* the program */
extern s32 av1_g_00421f38; /* the session */
extern s32 av1_g_003df320[][2]; /* the name and the picture of each thing that can be found; ends with "-1" */
extern f32 av1_g_003df4f8[]; /* where their pictures go */
extern f32 av1_g_003df510[];
extern f32 av1_g_003df528[]; /* where the pictures of the powers go */
extern f32 av1_g_003df548[];
extern u8 av1_g_00421b50[]; /* "phase" */
extern u8 av1_g_00421050[]; /* "%d" */
extern u8 av1_g_00420ce0[]; /* "plant" */
extern u8 av1_g_00420cf8[]; /* "yorbel" */
extern u8 av1_g_00421dd0[]; /* "moonstone" */
extern u8 av1_g_00421ee8[]; /* "Powerups" */
extern u8 av1_g_00421c10[]; /* "-1" */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_0000[0x10];
    Method set_image;
    u8 pad_0018[0x48];
    Method set_picture;
    u8 pad_0068[0x18];
    Method set_size;
    Method set_width;
    Method set_height;
    u8 pad_0098[0x18];
    Method set_position;
    u8 pad_00b8[0x30];
    Method move_to;
    u8 pad_00f0[0x10];
    Method set_colour;
    u8 pad_0108[0x18];
    Method method_120;
    u8 pad_0128[0x68];
    Method set_layer;
    u8 pad_0198[0x28];
    Method method_1c0;
    u8 pad_01c8[0x38];
    Method width;
    Method height;
    u8 pad_0210[0x1a0];
    Method method_3b0;
    u8 pad_03b8[0x38];
    Method method_3f0;
    u8 pad_03f8[0x10];
    Method method_408;
    Method method_410;
} SpriteVtbl;

typedef struct {
    u8 pad_0000[0x1a0];
    s32 vtbl;
    u8 pad_01a4[0x8];
    s32 word_1ac;
} Sprite;

/* The page that shows what was found so far. */
typedef struct {
    u8 pad_0000[0x170];
    s32 page;
    u8 pad_0174[0x2c];
    s32 vtbl;
    u8 pad_01a4[0x121c];
    u8 help[0x43c0];
    Sprite heading;
    u8 pad_5930[0x6c0];
    Sprite power[7];
    Sprite line;
    Sprite upper_band;
    Sprite lower_band;
    Sprite top_band;
    u8 pad_7280[0x2370];
    Sprite item[6];
    s32 word_a010;
    s32 word_a014;
    s32 level;
    u8 flag_a01c;
    u8 pad_a01d[0x3];
    s32 shown_phase;
    u8 flag_a024;
    u8 pad_a025[0x2];
    u8 phase;
    u8 pad_a028[0x8];
    Sprite pointer;
} StatusPage;

typedef struct {
    u8 pad_0000[0x2c];
    s32 word_2c;
} Fade;

typedef struct {
    u8 pad_0000[0x304];
    Fade fade[4];
} Page;

typedef struct {
    u8 pad_0000[0x104];
    u8 saved[4];
} App;

typedef struct {
    u8 pad_0000[0x1b0];
    s32 texture;
    u8 pad_01b4[0x8];
    s32 item_texture;
} Fonts;

typedef struct {
    u8 pad_0000[0x4];
    s32 level;
} Setup;

typedef struct {
    u8 pad_0000[0x21c];
    s32 setup;
    u8 pad_0220[0x36b8];
    s32 fonts;
} Session;

static __inline__ App *app(void) { return (App *)PS2_PTR(av1_gp_00421628); }
static __inline__ const Session *session(void) { return (const Session *)PS2_PTR(av1_g_00421f38); }
static __inline__ const Fonts *fonts(void) { return (const Fonts *)PS2_PTR(session()->fonts); }
static __inline__ Page *page(const StatusPage *self) { return (Page *)PS2_PTR(self->page); }

/* Opens the page and builds everything on it. */
void func_0012FEC0(StatusPage *self) {
    f32 width, height;
    s32 i, j;
    self->phase = (u8)av1_fn_001238f8(app()->saved, av1_g_00421b50);
    width = av1_fn_0033f728();
    height = av1_fn_0033f760();
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)self + method->delta, fonts()->texture, 0x12345678, 0, 1, 1);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_position;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)self + method->delta, 0.0f, 0.0f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_size;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)self + method->delta, width, height);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_colour;
        PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)self + method->delta, 0.0f, 0.0f, 0.0f, 0.6f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_120;
        PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)self + method->delta, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_layer;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)self + method->delta, 0x7000);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_3b0;
        PS2_CALLFN(void, (void *, s32, f32, f32, f32, f32), method->fn)((u8 *)self + method->delta, 0, 1.0f, 0.75f, 0.3f, 1.0f);
    }
    self->word_a010 = 0;
    self->word_a014 = 0;
    self->level = ((const Setup *)PS2_PTR(session()->setup))->level;
    if (self->level >= 20) self->level = 0;
    if (PS2_CALLFN(s32, (void *), ((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_3f0.fn)((u8 *)self + ((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_3f0.delta)) self->flag_a024 = 1;
    else self->flag_a024 = 0;
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_1c0;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)self + method->delta, 0);
    }
    av1_fn_00334980(&page(self)->fade[0]);
    av1_fn_00334980(&page(self)->fade[1]);
    av1_fn_00334980(&page(self)->fade[2]);
    av1_fn_00334980(&page(self)->fade[3]);
    av1_fn_00334750(&page(self)->fade[0], 0.0f, 0.2f);
    av1_fn_00334750(&page(self)->fade[1], 0.0f, 0.2f);
    av1_fn_00334750(&page(self)->fade[2], 0.0f, 0.2f);
    av1_fn_00334750(&page(self)->fade[3], 0.0f, 0.2f);
    av1_fn_00334750(&page(self)->fade[0], 1.0f, 1.0f);
    av1_fn_00334750(&page(self)->fade[1], 1.0f, 1.0f);
    av1_fn_00334750(&page(self)->fade[2], 1.0f, 1.0f);
    av1_fn_00334750(&page(self)->fade[3], 1.0f, 1.0f);
    av1_fn_0033ebb8(page(self), 0);
    av1_fn_0033f838(&self->heading, fonts()->texture, 41, 0, 1, 1);
    av1_fn_00340270(&self->heading, 0.5f, 0.02f);
    av1_fn_003402f0(&self->heading, av1_fn_00341120(&self->heading) * -0.5f, 0.0f);
    av1_fn_00340328(&self->heading);
    av1_fn_003404c8(&self->heading, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_003403f0(&self->heading, 0x6000);
    av1_fn_0033f838(&self->line, fonts()->texture, 32, 0, 1, 1);
    av1_fn_00340270(&self->line, 0.5f, 0.14f);
    av1_fn_003402f0(&self->line, av1_fn_00341120(&self->line) * -0.5f, 0.0f);
    av1_fn_00340328(&self->line);
    av1_fn_003404c8(&self->line, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_003403f0(&self->line, 0x6000);
    for (i = 0; i < 7; i++) {
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->power[i])->vtbl))->set_image;
            PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)&self->power[i] + method->delta, fonts()->texture, i + 34, 0, 1, 1);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->power[i])->vtbl))->set_position;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)&self->power[i] + method->delta, av1_g_003df528[i], av1_g_003df548[i]);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->power[i])->vtbl))->set_width;
            PS2_CALLFN(void, (void *, f32), method->fn)((u8 *)&self->power[i] + method->delta, PS2_CALLFN(f32, (void *), ((const SpriteVtbl *)PS2_PTR((&self->power[i])->vtbl))->width.fn)((u8 *)&self->power[i] + ((const SpriteVtbl *)PS2_PTR((&self->power[i])->vtbl))->width.delta) * 1.25f);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->power[i])->vtbl))->set_height;
            PS2_CALLFN(void, (void *, f32), method->fn)((u8 *)&self->power[i] + method->delta, PS2_CALLFN(f32, (void *), ((const SpriteVtbl *)PS2_PTR((&self->power[i])->vtbl))->height.fn)((u8 *)&self->power[i] + ((const SpriteVtbl *)PS2_PTR((&self->power[i])->vtbl))->height.delta) * 1.05f);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->power[i])->vtbl))->set_colour;
            PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)&self->power[i] + method->delta, 1.0f, 1.0f, 1.0f, 0.8f);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->power[i])->vtbl))->set_layer;
            PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)&self->power[i] + method->delta, 0x7000);
        }
    }
    av1_fn_0033f838(&self->upper_band, fonts()->texture, 0x12345678, 0, 1, 1);
    av1_fn_00340348(&self->upper_band, width, height * 0.08f);
    av1_fn_00340270(&self->upper_band, 0.0f, 0.27f);
    av1_fn_003403f0(&self->upper_band, -150);
    av1_fn_003404c8(&self->upper_band, 0.0f, 0.0f, 0.0f, 0.2f);
    av1_fn_0033f838(&self->lower_band, fonts()->texture, 0x12345678, 0, 1, 1);
    av1_fn_00340348(&self->lower_band, width, height * 0.08f);
    av1_fn_00340270(&self->lower_band, 0.0f, 0.4f);
    av1_fn_003403f0(&self->lower_band, -150);
    av1_fn_003404c8(&self->lower_band, 0.0f, 0.0f, 0.0f, 0.2f);
    av1_fn_0033f838(&self->top_band, fonts()->texture, 0x12345678, 0, 1, 1);
    av1_fn_00340348(&self->top_band, width, height * 0.1f);
    av1_fn_00340270(&self->top_band, 0.0f, 0.035f);
    av1_fn_003403f0(&self->top_band, -150);
    av1_fn_003408b8(&self->top_band, 0, 80, 157, 227, 204);
    av1_fn_003408b8(&self->top_band, 1, 80, 157, 227, 204);
    av1_fn_003408b8(&self->top_band, 2, 21, 73, 170, 204);
    av1_fn_003408b8(&self->top_band, 3, 21, 73, 170, 204);
    av1_fn_0033f838(&self->pointer, fonts()->texture, 56, 0, 1, 1);
    av1_fn_00340328(&self->pointer);
    av1_fn_003404c8(&self->pointer, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_003403f0(&self->pointer, 0x1000);
    av1_fn_00340348(&self->pointer, 40.0f, 40.0f);
    av1_fn_00340f10(&self->pointer);
    av1_fn_003403f0(self->help, 0x9000);
    av1_fn_00335e88(self->help, 0, 0, fonts()->texture, 23);
    av1_fn_00335e88(self->help, 2, 0, fonts()->item_texture, 33);
    switch (self->phase) {
    case 0:
        av1_fn_00335e88(self->help, 1, av1_fn_00343040(av1_g_00421050, av1_fn_00123dd0(app()->saved, av1_g_00420ce0)), fonts()->texture, 24);
        av1_fn_00335e88(self->help, 3, 0, fonts()->item_texture, 5);
        break;
    case 1:
        av1_fn_00335e88(self->help, 1, av1_fn_00343040(av1_g_00421050, av1_fn_00123dd0(app()->saved, av1_g_00420cf8)), fonts()->texture, 24);
        av1_fn_00335e88(self->help, 3, 0, fonts()->item_texture, 8);
        break;
    case 2:
        av1_fn_00335e88(self->help, 1, av1_fn_00343040(av1_g_00421050, av1_fn_00123dd0(app()->saved, av1_g_00421dd0)), fonts()->texture, 24);
        av1_fn_00335e88(self->help, 3, 0, fonts()->item_texture, 27);
        break;
    }
    av1_fn_00335e88(self->help, 4, av1_g_00421ee8, fonts()->texture, 26);
    av1_fn_00335e80(self->help, 1);
    for (j = 0; j < 2; j++) {
        f32 x, y;
        x = j == 0 ? width * 0.1f : width * 0.41f;
        av1_fn_003362c0(self->help, j, 1.0f, 1.0f);
        av1_fn_003362c0(self->help, j + 2, 0.6f, 0.6f);
        y = height * 0.85f;
        av1_fn_00336280(self->help, j, x, y);
        av1_fn_00336280(self->help, j + 2, x + 40.0f, y + 10.0f);
    }
    av1_fn_003362c0(self->help, 4, 0.8f, 0.8f);
    av1_fn_00336280(self->help, 4, width * 0.7f, height * 0.87f);
    av1_fn_003361e0(self->help, 4, 10.0f, 0.0f);
    av1_fn_00336258(self->help, 1, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_00336208(self->help, 1, 1.0f);
    av1_fn_00336040(self->help, 30.0f, -4.0f, 0.0f);
    av1_fn_003361e0(self->help, 1, 50.0f, 0.0f);
    for (i = 0; av1_fn_003811d0(PS2_PTR(av1_g_003df320[i][0]), av1_g_00421c10); i++) {
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->item[i])->vtbl))->set_picture;
            PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)&self->item[i] + method->delta, fonts()->item_texture, av1_g_003df320[i][1], 0, 1, 1);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->item[i])->vtbl))->set_size;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)&self->item[i] + method->delta, 50.0f, 50.0f);
        }
        if (av1_fn_001238f8(app()->saved, PS2_PTR(av1_g_003df320[i][0]))) {
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->item[i])->vtbl))->set_colour;
                PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)&self->item[i] + method->delta, 1.0f, 1.0f, 1.0f, 1.0f);
            }
        } else {
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->item[i])->vtbl))->set_colour;
                PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)&self->item[i] + method->delta, 0.0f, 0.0f, 0.0f, 0.8f);
            }
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->item[i])->vtbl))->move_to;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)&self->item[i] + method->delta, width * 0.2f + av1_g_003df4f8[i], height * 0.15f + av1_g_003df510[i]);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->item[i])->vtbl))->set_layer;
            PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)&self->item[i] + method->delta, 0x8000);
        }
    }
    self->flag_a01c = 0;
    self->shown_phase = self->phase;
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_408;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_410;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
    }
}
