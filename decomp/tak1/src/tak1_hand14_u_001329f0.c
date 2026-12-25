#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00123770(void *saved, const void *name, const void *a2, s32 level); /* how many things of a kind were found in a level */
extern s32 av1_fn_00123dd0(void *saved, const void *name); /* how many things of a kind were found */
extern void av1_fn_00334750(void *fade, f32 time, f32 level);
extern void av1_fn_00336208(void *help, s32 which, f32 a2);
extern void av1_fn_00334b58(void *fade, s32 repeat);
extern void av1_fn_00336230(void *help, s32 which, f32 a2);
extern void av1_fn_0033ebb8(void *page, s32 a1);
extern f32 av1_fn_0033f728(void); /* the width of the screen */
extern f32 av1_fn_0033f760(void); /* the height of the screen */
extern void av1_fn_00340e98(void *part);
extern void av1_fn_00340f10(void *part);
extern const void *av1_fn_00343040(const void *format, ...); /* makes a text */
extern s32 av1_fn_003811d0(const void *a, const void *b); /* compares two texts */
extern s32 av1_fn_00385298(const void *a, const void *b); /* compares two texts */
extern s32 av1_gp_00421628; /* the program */
extern s32 av1_g_00421f38; /* the session */
extern s32 av1_g_003ded38[][7]; /* what the levels are called */
extern s32 av1_g_0042d780[][10]; /* everything that can be collected; ends with "-1" */
extern u8 av1_g_00420b48[]; /* a text */
extern u8 av1_g_00421c10[]; /* "-1" */
extern u8 av1_g_00420ce0[]; /* "plant" */
extern u8 av1_g_00420cf8[]; /* "yorbel" */
extern u8 av1_g_00421dd0[]; /* "moonstone" */
extern u8 av1_g_00421f08[]; /* "visited" */
extern u8 av1_g_00421f10[]; /* "%d / %d" */
extern u8 av1_g_003f1cc8[]; /* "TOTAL COLLECTED:" */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_0000[0x60];
    Method set_picture;
    u8 pad_0068[0x18];
    Method set_size;
    u8 pad_0088[0x60];
    Method move_to;
    u8 pad_00f0[0x10];
    Method set_colour;
    u8 pad_0108[0xb8];
    Method method_1c0;
    u8 pad_01c8[0x38];
    Method width;
    u8 pad_0208[0x1a0];
    Method set_text;
    Method set_text_colour;
    Method set_text_size;
    u8 pad_03c0[0x28];
    Method method_3e8;
} SpriteVtbl;

typedef struct {
    u8 pad_0000[0xe8];
    Method move_to;
    u8 pad_00f0[0x280];
    Method width;
    u8 pad_0378[0x28];
    Method method_3a0;
    u8 pad_03a8[0x40];
    Method method_3e8;
    u8 pad_03f0[0x8];
    Method method_3f8;
} LabelVtbl;

typedef struct {
    u8 pad_0000[0x170];
    s32 page;
    u8 pad_0174[0x2c];
    s32 vtbl;
    u8 pad_01a4[0x8];
    s32 word_1ac;
} Sprite;

typedef struct {
    u8 pad_0000[0x1a0];
    s32 vtbl;
    u8 pad_01a4[0x58];
    s32 word_1fc;
} Label;

/* The page that shows what was found so far. */
typedef struct {
    u8 pad_0000[0x1a0];
    s32 vtbl;
    u8 pad_01a4[0x1c];
    Label label[4];
    u8 pad_09c0[0xa00];
    u8 help[0x43c0];
    u8 pad_5780[0x17a0];
    Sprite lower_band;
    u8 pad_70d0[0x360];
    Sprite picture;
    u8 pad_75e0[0x2a38];
    s32 level;
    u8 pad_a01c[0x4];
    s32 shown_phase;
    u8 pad_a024[0xc];
    Sprite pointer;
} StatusPage;

typedef struct {
    u8 pad_0000[0x2c];
    s32 word_2c;
} Fade;

typedef struct {
    u8 pad_0000[0x244];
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
    u8 pad_0000[0x38d8];
    s32 fonts;
} Session;

static __inline__ App *app(void) { return (App *)PS2_PTR(av1_gp_00421628); }
static __inline__ const Fonts *fonts(void) { return (const Fonts *)PS2_PTR(((const Session *)PS2_PTR(av1_g_00421f38))->fonts); }
static __inline__ Page *page(const StatusPage *self) { return (Page *)PS2_PTR(self->picture.page); }

/* The object a method works on. */
static __inline__ u8 *target(void *object, const Method *method) { return (u8 *)object + method->delta; }

/* Fills the page in for the level that is shown: what was found there and in the whole game. */
void func_001329F0(StatusPage *self) {
    s32 different = 0;
    s32 i = 0;
    s32 total = 0;
    f32 width = av1_fn_0033f728();
    f32 height = av1_fn_0033f760();
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_3e8;
        PS2_CALLFN(void, (void *), method->fn)(target(self, method));
    }
    av1_fn_00340e98(&self->lower_band);
    av1_fn_00340f10(&self->pointer);
    for (; av1_fn_003811d0(PS2_PTR(av1_g_0042d780[i][0]), av1_g_00421c10); i++) {
        switch (self->shown_phase) {
        case 0: different = av1_fn_00385298(PS2_PTR(av1_g_0042d780[i][0]), av1_g_00420ce0); break;
        case 1: different = av1_fn_00385298(PS2_PTR(av1_g_0042d780[i][0]), av1_g_00420cf8); break;
        case 2: different = av1_fn_00385298(PS2_PTR(av1_g_0042d780[i][0]), av1_g_00421dd0); break;
        }
        if (different == 0 && av1_g_0042d780[i][1] == self->level) total = av1_g_0042d780[i][6];
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[0])->vtbl))->method_3a0;
        PS2_CALLFN(void, (void *, f32, f32, f32, f32, f32), method->fn)(target(&self->label[0], method), 40.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[0])->vtbl))->method_3f8;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->label[0], method), width * 0.6f, height * 0.85f);
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[0])->vtbl))->method_3e8;
        PS2_CALLFN(void, (void *, f32), method->fn)(target(&self->label[0], method), width * 0.6f);
    }
    if (av1_fn_00123770(app()->saved, av1_g_00421f08, av1_g_00420b48, self->level)) {
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
            PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 0, PS2_PTR(av1_g_003ded38[self->level][1]));
        }
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[0])->vtbl))->move_to;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->label[0], method), (width - PS2_CALLFN(f32, (void *), ((const LabelVtbl *)PS2_PTR((&self->label[0])->vtbl))->width.fn)(target(&self->label[0], &((const LabelVtbl *)PS2_PTR((&self->label[0])->vtbl))->width))) * 0.5f, height * 0.25f + 10.0f);
    }
    switch (self->shown_phase) {
    case 0:
        {
            s32 found = av1_fn_00123770(app()->saved, av1_g_00420ce0, av1_g_00420b48, self->level);
            if (found > total) found = total;
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
                PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 1, av1_fn_00343040(av1_g_00421f10, found, total));
            }
        }
        {
            s32 found = av1_fn_00123dd0(app()->saved, av1_g_00420ce0);
            if (found > 12) found = 12;
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
                PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 3, av1_fn_00343040(av1_g_00421f10, found, 12));
            }
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture)->vtbl))->set_picture;
            PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->picture, method), fonts()->item_texture, 5, 0, 1, 1);
        }
        break;
    case 1:
        {
            s32 found = av1_fn_00123770(app()->saved, av1_g_00420cf8, av1_g_00420b48, self->level);
            if (found > total) found = total;
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
                PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 1, av1_fn_00343040(av1_g_00421f10, found, total));
            }
        }
        {
            s32 found = av1_fn_00123dd0(app()->saved, av1_g_00420cf8);
            if (found > 200) found = 200;
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
                PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 3, av1_fn_00343040(av1_g_00421f10, found, 200));
            }
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture)->vtbl))->set_picture;
            PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->picture, method), fonts()->item_texture, 8, 0, 1, 1);
        }
        break;
    case 2:
        {
            s32 found = av1_fn_00123770(app()->saved, av1_g_00421dd0, av1_g_00420b48, self->level);
            if (found > total) found = total;
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
                PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 1, av1_fn_00343040(av1_g_00421f10, found, total));
            }
        }
        {
            s32 found = av1_fn_00123dd0(app()->saved, av1_g_00421dd0);
            if (found > 3) found = 3;
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
                PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 3, av1_fn_00343040(av1_g_00421f10, found, 3));
            }
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture)->vtbl))->set_picture;
            PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)(target(&self->picture, method), fonts()->item_texture, 27, 0, 1, 1);
        }
        break;
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_size;
        PS2_CALLFN(void, (void *, s32, f32, f32, f32), method->fn)(target(self, method), 1, 30.0f, -4.0f, 0.5f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_colour;
        PS2_CALLFN(void, (void *, s32, f32, f32, f32, f32), method->fn)(target(self, method), 1, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[1])->vtbl))->move_to;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->label[1], method), (width - PS2_CALLFN(f32, (void *), ((const LabelVtbl *)PS2_PTR((&self->label[1])->vtbl))->width.fn)(target(&self->label[1], &((const LabelVtbl *)PS2_PTR((&self->label[1])->vtbl))->width))) * 0.5f, height * 0.52f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
        PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 2, av1_g_003f1cc8);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_colour;
        PS2_CALLFN(void, (void *, s32, f32, f32, f32, f32), method->fn)(target(self, method), 2, 1.0f, 0.75f, 0.3f, 1.0f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_size;
        PS2_CALLFN(void, (void *, s32, f32, f32, f32), method->fn)(target(self, method), 2, 35.0f, -4.0f, 0.5f);
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[2])->vtbl))->move_to;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->label[2], method), (width - PS2_CALLFN(f32, (void *), ((const LabelVtbl *)PS2_PTR((&self->label[2])->vtbl))->width.fn)(target(&self->label[2], &((const LabelVtbl *)PS2_PTR((&self->label[2])->vtbl))->width))) * 0.5f, height * 0.6f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_size;
        PS2_CALLFN(void, (void *, s32, f32, f32, f32), method->fn)(target(self, method), 3, 30.0f, -4.0f, 0.5f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_colour;
        PS2_CALLFN(void, (void *, s32, f32, f32, f32, f32), method->fn)(target(self, method), 3, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[3])->vtbl))->move_to;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->label[3], method), (width - PS2_CALLFN(f32, (void *), ((const LabelVtbl *)PS2_PTR((&self->label[3])->vtbl))->width.fn)(target(&self->label[3], &((const LabelVtbl *)PS2_PTR((&self->label[3])->vtbl))->width))) * 0.5f, height * 0.69f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture)->vtbl))->set_colour;
        PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)(target(&self->picture, method), 1.0f, 1.0f, 1.0f, 1.0f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture)->vtbl))->set_size;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->picture, method), 80.0f, 80.0f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture)->vtbl))->move_to;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->picture, method), (width - PS2_CALLFN(f32, (void *), ((const SpriteVtbl *)PS2_PTR((&self->picture)->vtbl))->width.fn)(target(&self->picture, &((const SpriteVtbl *)PS2_PTR((&self->picture)->vtbl))->width))) * 0.5f, height * 0.35f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture)->vtbl))->method_1c0;
        PS2_CALLFN(void, (void *, s32), method->fn)(target(&self->picture, method), 0);
    }
    av1_fn_00334750(&page(self)->fade[0], 0.0f, 1.0f);
    av1_fn_00334750(&page(self)->fade[0], 1.5f, 0.7f);
    av1_fn_00334750(&page(self)->fade[0], 3.0f, 1.0f);
    av1_fn_00334b58(&page(self)->fade[0], 1);
    av1_fn_00334750(&page(self)->fade[1], 0.0f, 1.0f);
    av1_fn_00334750(&page(self)->fade[1], 1.5f, 0.7f);
    av1_fn_00334750(&page(self)->fade[1], 3.0f, 1.0f);
    av1_fn_00334b58(&page(self)->fade[1], 1);
    av1_fn_00334750(&page(self)->fade[2], 0.0f, 1.0f);
    av1_fn_00334750(&page(self)->fade[2], 1.5f, 0.7f);
    av1_fn_00334750(&page(self)->fade[2], 3.0f, 1.0f);
    av1_fn_00334b58(&page(self)->fade[2], 1);
    av1_fn_00334750(&page(self)->fade[3], 0.0f, 1.0f);
    av1_fn_00334750(&page(self)->fade[3], 1.5f, 0.7f);
    av1_fn_00334750(&page(self)->fade[3], 3.0f, 1.0f);
    av1_fn_00334b58(&page(self)->fade[3], 1);
    av1_fn_0033ebb8(page(self), 1);
    av1_fn_00336230(self->help, 1, 0.0f);
    av1_fn_00336208(self->help, 1, 0.0f);
    av1_fn_00336230(self->help, 3, 0.0f);
    av1_fn_00336208(self->help, 3, 0.0f);
}
