#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001238f8(void *saved, const void *name); /* a number in the saved game */
extern void av1_fn_00334750(void *fade, f32 time, f32 level);
extern void av1_fn_00336208(void *help, s32 which, f32 a2);
extern void av1_fn_00334b58(void *fade, s32 repeat);
extern void av1_fn_00336230(void *help, s32 which, f32 a2);
extern void av1_fn_0033ebb8(void *page, s32 a1);
extern f32 av1_fn_0033f728(void); /* the width of the screen */
extern f32 av1_fn_0033f760(void); /* the height of the screen */
extern void av1_fn_00340f10(void *part);
extern const void *av1_fn_00343040(const void *format, ...); /* makes a text */
extern s32 av1_fn_003811d0(const void *a, const void *b); /* compares two texts */
extern f32 av1_fn_0037d068(f32 value, f32 divisor); /* the remainder of a division */
extern s32 av1_gp_00421628; /* the program */
extern s32 av1_g_00421f38; /* the session */
extern s32 av1_g_0042d780[][10]; /* everything that can be collected; ends with "-1" */
extern u8 av1_g_00421c10[]; /* "-1" */
extern u8 av1_g_003f1ce0[]; /* "Unknown Juju Power" */
extern u8 av1_g_00421f18[]; /* "COST: %d" */
extern u8 av1_g_00421f28[]; /* "JUJU" */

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
    Method hide;
    u8 pad_01d0[0x1d8];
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
    Sprite picture[20];
    u8 pad_95f0[0xa24];
    s32 chosen;
    u8 pad_a018[0x18];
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
    u8 pad_0000[0x24c];
    s32 player;
    u8 pad_0250[0x4];
    s32 player_count;
    u8 pad_0258[0x3680];
    s32 fonts;
} Session;

typedef struct {
    u8 pad_0000[0x8];
    s32 cost;
} Power;

typedef struct {
    u8 pad_0000[0x3e48];
    s32 powers;
} Player;

typedef struct {
    u8 pad_0000[0x310];
    s32 known;
    s32 unknown;
} Powers;

/* One kind of thing that can be collected. */
typedef struct {
    s32 name;
    u8 pad_0004[0x5];
    u8 kind;
    u8 pad_000a[0x1a];
    s32 word_24;
} Collectable;

static __inline__ App *app(void) { return (App *)PS2_PTR(av1_gp_00421628); }
static __inline__ const Session *session(void) { return (const Session *)PS2_PTR(av1_g_00421f38); }
static __inline__ const Fonts *fonts(void) { return (const Fonts *)PS2_PTR(session()->fonts); }
static __inline__ const Player *player(void) { return (const Player *)PS2_PTR(session()->player_count ? session()->player : 0); }
static __inline__ const Powers *powers(const Player *owner) { return (const Powers *)PS2_PTR(owner->powers); }
static __inline__ Page *page(const Sprite *sprite) { return (Page *)PS2_PTR(sprite->page); }

/* The object a method works on. */
static __inline__ u8 *target(void *object, const Method *method) { return (u8 *)object + method->delta; }

/* Fills in the page of the powers: a picture for each, and what the chosen one is called, does and costs. */
void func_00133420(StatusPage *self) {
    s32 shown = -1;
    s32 i = 0;
    s32 slot = 0;
    f32 width = av1_fn_0033f728();
    f32 row = 0.0f;
    f32 left = 110.0f;
    f32 height = av1_fn_0033f760();
    f32 top = 140.0f;
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->method_3e8;
        PS2_CALLFN(void, (void *), method->fn)(target(self, method));
    }
    av1_fn_00340f10(&self->lower_band);
    av1_fn_00340f10(&self->pointer);
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_size;
        PS2_CALLFN(void, (void *, s32, f32, f32, f32), method->fn)(target(self, method), 1, 30.0f, -4.0f, 0.5f);
    }
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_colour;
        PS2_CALLFN(void, (void *, s32, f32, f32, f32, f32), method->fn)(target(self, method), 1, 1.0f, 1.0f, 1.0f, 1.0f);
    }
    for (; av1_fn_003811d0(PS2_PTR(av1_g_0042d780[i][0]), av1_g_00421c10); i++) {
        if (((const Collectable *)av1_g_0042d780[i])->kind == 1 || ((const Collectable *)av1_g_0042d780[i])->kind == 2) {
            s32 found;
            shown++;
            if (av1_fn_0037d068((f32)shown, 8.0f) == 0.0f) row += 45.0f;
            if (av1_fn_001238f8(app()->saved, PS2_PTR(av1_g_0042d780[i][0]))) {
                found = 1;
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture[shown])->vtbl))->set_picture;
                    PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)&self->picture[shown] + method->delta, fonts()->item_texture, av1_g_0042d780[i][8], 0, 1, 1);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture[shown])->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)&self->picture[shown] + method->delta, 0.6f, 0.6f, 0.6f, 1.0f);
                }
            } else {
                found = 0;
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture[shown])->vtbl))->set_picture;
                    PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)&self->picture[shown] + method->delta, fonts()->item_texture, 34, 0, 1, 1);
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture[shown])->vtbl))->set_colour;
                    PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)&self->picture[shown] + method->delta, 0.6f, 0.6f, 0.6f, 0.8f);
                }
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture[shown])->vtbl))->hide;
                PS2_CALLFN(void, (void *), method->fn)((u8 *)&self->picture[shown] + method->delta);
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture[shown])->vtbl))->move_to;
                PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)&self->picture[shown] + method->delta, left + av1_fn_0037d068((f32)slot, 8.0f) * 55.0f, top + row);
            }
            {
                const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture[shown])->vtbl))->set_size;
                PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)&self->picture[shown] + method->delta, 35.0f, 35.0f);
            }
            if (self->chosen == slot) {
                if (found) {
                    const Player *owner = player();
                    s32 cost;
                    {
                        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
                        PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 1, PS2_PTR(av1_g_0042d780[i][5]));
                    }
                    {
                        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_colour;
                        PS2_CALLFN(void, (void *, s32, f32, f32, f32, f32), method->fn)(target(self, method), 2, 1.0f, 0.75f, 0.3f, 1.0f);
                    }
                    {
                        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_size;
                        PS2_CALLFN(void, (void *, s32, f32, f32, f32), method->fn)(target(self, method), 2, 30.0f, -4.0f, 0.0f);
                    }
                    {
                        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
                        PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 2, PS2_PTR(av1_g_0042d780[i][3]));
                    }
                    {
                        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_colour;
                        PS2_CALLFN(void, (void *, s32, f32, f32, f32, f32), method->fn)(target(self, method), 3, 1.0f, 0.75f, 0.3f, 1.0f);
                    }
                    {
                        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_size;
                        PS2_CALLFN(void, (void *, s32, f32, f32, f32), method->fn)(target(self, method), 3, 30.0f, -4.0f, 1.0f);
                    }
                    if (av1_fn_003811d0(PS2_PTR(av1_g_0042d780[i][4]), av1_g_003f1ce0) == 0) cost = ((const Power *)PS2_PTR(powers(owner)->unknown))[av1_g_0042d780[i][7]].cost;
                    else cost = ((const Power *)PS2_PTR(powers(owner)->known))[av1_g_0042d780[i][7]].cost;
                    {
                        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
                        PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 3, av1_fn_00343040(av1_g_00421f18, cost));
                    }
                } else {
                    {
                        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
                        PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 1, PS2_PTR(av1_g_0042d780[i][4]));
                    }
                    {
                        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_colour;
                        PS2_CALLFN(void, (void *, s32, f32, f32, f32, f32), method->fn)(target(self, method), 2, 1.0f, 1.0f, 1.0f, 0.0f);
                    }
                    {
                        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text_colour;
                        PS2_CALLFN(void, (void *, s32, f32, f32, f32, f32), method->fn)(target(self, method), 3, 1.0f, 1.0f, 1.0f, 0.0f);
                    }
                }
                {
                    const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->picture[self->chosen])->vtbl))->method_1c0;
                    PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)&self->picture[self->chosen] + method->delta, 0);
                }
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[0], 0.0f, 1.0f);
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[0], 1.5f, 0.7f);
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[0], 3.0f, 1.0f);
                av1_fn_00334b58(&page(&self->picture[self->chosen])->fade[0], 1);
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[1], 0.0f, 1.0f);
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[1], 1.5f, 0.7f);
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[1], 3.0f, 1.0f);
                av1_fn_00334b58(&page(&self->picture[self->chosen])->fade[1], 1);
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[2], 0.0f, 1.0f);
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[2], 1.5f, 0.7f);
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[2], 3.0f, 1.0f);
                av1_fn_00334b58(&page(&self->picture[self->chosen])->fade[2], 1);
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[3], 0.0f, 1.0f);
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[3], 1.5f, 0.7f);
                av1_fn_00334750(&page(&self->picture[self->chosen])->fade[3], 3.0f, 1.0f);
                av1_fn_00334b58(&page(&self->picture[self->chosen])->fade[3], 1);
                av1_fn_0033ebb8(page(&self->picture[self->chosen]), 1);
            }
            slot++;
        }
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[1])->vtbl))->method_3e8;
        PS2_CALLFN(void, (void *, f32), method->fn)(target(&self->label[1], method), width * 0.6f);
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[1])->vtbl))->move_to;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->label[1], method), (width - PS2_CALLFN(f32, (void *), ((const LabelVtbl *)PS2_PTR((&self->label[1])->vtbl))->width.fn)(target(&self->label[1], &((const LabelVtbl *)PS2_PTR((&self->label[1])->vtbl))->width))) * 0.5f, height * 0.65f);
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[2])->vtbl))->move_to;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->label[2], method), (width - PS2_CALLFN(f32, (void *), ((const LabelVtbl *)PS2_PTR((&self->label[2])->vtbl))->width.fn)(target(&self->label[2], &((const LabelVtbl *)PS2_PTR((&self->label[2])->vtbl))->width))) * 0.5f, height * 0.58f);
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[3])->vtbl))->move_to;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->label[3], method), width * 0.67f, height * 0.58f);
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
    {
        const Method *method = &((const SpriteVtbl *)PS2_PTR(self->vtbl))->set_text;
        PS2_CALLFN(void, (void *, s32, const void *), method->fn)(target(self, method), 0, av1_g_00421f28);
    }
    {
        const Method *method = &((const LabelVtbl *)PS2_PTR((&self->label[0])->vtbl))->move_to;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)(target(&self->label[0], method), (width - PS2_CALLFN(f32, (void *), ((const LabelVtbl *)PS2_PTR((&self->label[0])->vtbl))->width.fn)(target(&self->label[0], &((const LabelVtbl *)PS2_PTR((&self->label[0])->vtbl))->width))) * 0.5f, height * 0.25f + 10.0f);
    }
    av1_fn_00336230(self->help, 4, 0.0f);
    av1_fn_00336208(self->help, 4, 0.0f);
}
