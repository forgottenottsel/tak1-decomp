#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a class table. */
typedef struct { s16 delta; s16 index; s32 fn; } Method;

typedef struct {
    u8 pad_000[0xc0];
    Method set_scale;        /* 0x0c0 */
    u8 pad_0c8[0x20];
    Method set_position;     /* 0x0e8 */
    u8 pad_0f0[0x230];
    Method set_text;         /* 0x320 */
} WidgetTable;

/* One line of text of a dialog. */
typedef struct { u8 pad_000[0x1a0]; s32 table; u8 pad_1a4[0x5c]; } Line;

/* A label with a picture of its own. */
typedef struct { u8 pad_000[0x1a0]; s32 table; u8 pad_1a4[0x1c]; u8 icon[0x3c0]; } Label;

typedef struct { u8 pad_0000[0x6100]; Line lines[4]; u8 pad_6900[0x800]; } Dialog;

typedef struct { s32 items; s32 count; s32 selected; } List;

typedef struct {
    u8 pad_00000[0x780e0];
    Dialog dialog;           /* 0x780e0 */
    Label more;              /* 0x7f1e0 */
    Label accept;            /* 0x7f760 */
    Label cancel;            /* 0x7fce0 */
    u8 pad_80260[0x580];
    List slots;              /* 0x807e0 */
} Page;

typedef struct { u8 pad_0000[0x104]; u8 names[1]; } Game;
typedef struct { u8 pad_0000[0x38d8]; s32 fonts; } Session;
typedef struct { u8 pad_0000[0x1b0]; s32 menu_font; } Fonts;

extern s32 av1_fn_00123620(void *names, s32 item, s32 a2); /* the text for a slot */
extern void av1_fn_0033b310(void *dialog, const void *a1);
extern void av1_fn_0033b358(void *dialog, f32 a1, f32 a2, f32 a3);
extern void av1_fn_0033b3b0(void *dialog, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_fn_0033dd88(void *dialog, s32 line, const void *text);
extern void av1_fn_0033ddc8(void *dialog, s32 line, f32 x, f32 y);
extern void av1_fn_0033de40(void *dialog, s32 line, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033f838(void *dialog, s32 font, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_00340270(void *widget, f32 x, f32 y);
extern void av1_fn_003402e0(void *widget, f32 x, f32 y);
extern void av1_fn_00340348(void *icon, f32 width, f32 height);
extern void av1_fn_003404c8(void *widget, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 av1_fn_003821d0(void *to, const void *format, ...); /* sprintf */
extern s32 av1_gp_00421628; /* the game */
extern s32 av1_g_00421f38; /* the session */
extern u8 av1_g_003f1c08[];
extern u8 av1_g_003f1c30[];
extern u8 av1_g_00420db8[];
extern u8 av1_g_00421eb0[];
extern u8 av1_g_00421eb8[];
extern u8 av1_g_00421ec8[];
extern u8 av1_g_00421ed0[];
extern u8 av1_g_00421ed8[];

#define SESSION ((const Session *)PS2_PTR(av1_g_00421f38))
#define MENU_FONT (((const Fonts *)PS2_PTR(SESSION->fonts))->menu_font)
#define NAMES (((Game *)PS2_PTR(av1_gp_00421628))->names)
/* The part of an object that a method works on. */
static __inline__ void *adjusted(void *object, const Method *method) { return (u8 *)object + method->delta; }
#define METHOD(widget, name) (&((const WidgetTable *)PS2_PTR((widget).table))->name)
#define SELF(widget, name) adjusted(&(widget), METHOD(widget, name))
#define SET_POSITION(widget, x, y) \
    PS2_CALLFN(void, (void *, f32, f32), METHOD(widget, set_position)->fn)(SELF(widget, set_position), x, y)
#define SET_SCALE(widget, x, y) \
    PS2_CALLFN(void, (void *, f32, f32), METHOD(widget, set_scale)->fn)(SELF(widget, set_scale), x, y)
#define SET_TEXT(widget, method, text, font, width, height) \
    PS2_CALLFN(void, (void *, const void *, s32, s32, s32), (method)->fn)( \
        adjusted(&(widget), method), text, font, width, height)

/* Fills the page that asks whether one saved game may be written over another. */
void func_0012C7C0(Page *self, s32 source) {
    Dialog *dialog = &self->dialog;
    u8 text[200];
    s32 target = 0;
    const Method *set_text;

    av1_fn_0033f838(dialog, MENU_FONT, 9, 0, 1, 1);
    av1_fn_003402e0(dialog, 0.5f, 0.5f);
    av1_fn_00340270(dialog, 0.5f, 0.5f);
    av1_fn_003404c8(dialog, 0.0f, 0.0f, 0.0f, 0.0f);
    av1_fn_0033b358(dialog, 56.0f, -4.0f, 0.5f);
    av1_fn_0033b3b0(dialog, 1, 0xff, 2, 2);
    av1_fn_0033b310(dialog, av1_g_00421eb0);
    if (self->slots.count != 0) target = ((const s32 *)PS2_PTR(self->slots.items))[self->slots.selected];
    av1_fn_003821d0(text, av1_g_003f1c08, av1_fn_00123620(NAMES, source, 1), av1_fn_00123620(NAMES, target, 0));
    SET_POSITION(self->dialog.lines[0], 0.0f, -50.0f);
    av1_fn_0033dd88(dialog, 0, av1_g_00421eb8);
    av1_fn_0033ddc8(dialog, 0, 30.0f, -4.0f);
    av1_fn_0033de40(dialog, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    SET_POSITION(self->dialog.lines[1], 0.0f, -20.0f);
    av1_fn_0033dd88(dialog, 1, PS2_PTR(av1_fn_00123620(NAMES, source, 1)));
    av1_fn_0033ddc8(dialog, 1, 30.0f, -4.0f);
    av1_fn_0033de40(dialog, 1, 1.0f, 0.75f, 0.3f, 1.0f);
    SET_POSITION(self->dialog.lines[2], 0.0f, 10.0f);
    av1_fn_0033dd88(dialog, 2, av1_g_003f1c30);
    av1_fn_0033ddc8(dialog, 2, 30.0f, -4.0f);
    av1_fn_0033de40(dialog, 2, 1.0f, 1.0f, 1.0f, 1.0f);
    SET_POSITION(self->dialog.lines[3], 0.0f, 40.0f);
    av1_fn_0033dd88(dialog, 3, PS2_PTR(av1_fn_00123620(NAMES, target, 0)));
    av1_fn_0033ddc8(dialog, 3, 30.0f, -4.0f);
    av1_fn_0033de40(dialog, 3, 1.0f, 0.75f, 0.3f, 1.0f);
    if (self->slots.count > 1) {
        set_text = METHOD(self->more, set_text);
        SET_TEXT(self->more, set_text, av1_g_00421ec8, MENU_FONT, 30, 30);
    }
    set_text = METHOD(self->accept, set_text);
    SET_TEXT(self->accept, set_text, target == 0 ? av1_g_00421ed0 : av1_g_00421ed8, MENU_FONT, 23, 23);
    set_text = METHOD(self->cancel, set_text);
    SET_TEXT(self->cancel, set_text, av1_g_00420db8, MENU_FONT, 22, 22);
    SET_POSITION(self->more, 65.0f, 240.0f);
    if (self->slots.count < 2) {
        SET_POSITION(self->accept, 110.0f, 234.0f);
        SET_POSITION(self->cancel, 200.0f, 234.0f);
    } else {
        SET_POSITION(self->accept, 155.0f, 234.0f);
        SET_POSITION(self->cancel, 245.0f, 234.0f);
    }
    av1_fn_00340348(self->more.icon, 50.0f, 50.0f);
    av1_fn_00340348(self->accept.icon, 30.0f, 30.0f);
    av1_fn_00340348(self->cancel.icon, 30.0f, 30.0f);
    SET_SCALE(self->more, 0.8f, 0.8f);
    SET_SCALE(self->accept, 0.8f, 0.8f);
    SET_SCALE(self->cancel, 0.8f, 0.8f);
}
