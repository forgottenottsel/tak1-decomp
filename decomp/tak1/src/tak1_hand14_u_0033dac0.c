#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A virtual function, as the game's compiler stores it. */
typedef struct { s16 this_offset; s16 index; s32 function; } Method;

typedef struct {
    u8 pad000[0x1a0];
    s32 methods;            /* 0x1a0 */
    u8 pad1a4[0x5c];
} Widget;

enum { ROWS = 8, COLUMNS = 4 };

typedef struct {
    Widget base;
    u8 pad200[0x2f60];
    u8 title[0x2fa0];       /* 0x3160 */
    Widget rows[ROWS];      /* 0x6100 */
} Table;

enum {
    HIDE = 6, SET_SIZE = 16, SET_ANCHOR = 22, SET_PIVOT = 28, SET_BACKGROUND = 32,
    SET_TITLE_COLOR = 104, SET_TITLE_SIZE = 105, SET_TITLE_STYLE = 106,
    SET_ROW_COLOR = 109, SET_ROW_SIZE = 110, SET_ROW_STYLE = 111,
    SET_COLUMN_PLACE = 115, SET_COLUMN_SIZE = 116
};

extern void av1_fn_0033a948(void *self);
extern void av1_fn_003404c8(void *title, f32 red, f32 green, f32 blue, f32 alpha);

#define METHOD(widget, i) (((const Method *)PS2_PTR((widget)->methods))[i])
#define CALL(ret, args, widget, i) PS2_CALLFN(ret, args, METHOD(widget, i).function)((u8 *)(widget) + METHOD(widget, i).this_offset

/* Lays out the table: hides its rows, then sets colours, sizes and places of the title, rows and columns. */
void func_0033DAC0(Table *self) {
    s32 i;

    av1_fn_0033a948(self);
    for (i = 0; i < ROWS; i++) CALL(void, (void *), &self->rows[i], HIDE));
    CALL(void, (void *, f32, f32), &self->base, SET_SIZE), 320.0f, 256.0f);
    CALL(void, (void *, f32, f32), &self->base, SET_PIVOT), 0.5f, 0.5f);
    CALL(s32, (void *, f32, f32), &self->base, SET_ANCHOR), 0.5f, 0.5f);
    CALL(s32, (void *, f32, f32, f32, f32), &self->base, SET_BACKGROUND), 0.0f, 0.0f, 0.7f, 0.4f);
    av1_fn_003404c8(self->title, 1.0f, 1.0f, 0.6f, 1.0f);
    CALL(s32, (void *, f32, f32, f32, f32), &self->base, SET_TITLE_COLOR), 1.0f, 1.0f, 0.6f, 1.0f);
    CALL(s32, (void *, f32, f32, f32), &self->base, SET_TITLE_SIZE), 75.0f, 0.0f, 0.5f);
    CALL(s32, (void *, s32, s32, s32, s32), &self->base, SET_TITLE_STYLE), 1, 0xff, 2, 2);
    for (i = 0; i < ROWS; i++) {
        CALL(void, (void *, s32, f32, f32, f32, f32), &self->base, SET_ROW_COLOR), i, 1.0f, 1.0f, 0.6f, 1.0f);
        CALL(void, (void *, s32, f32, f32), &self->base, SET_ROW_SIZE), i, 40.0f, 0.0f);
        CALL(void, (void *, s32, s32, s32, s32, s32), &self->base, SET_ROW_STYLE), i, 0, 0xff, 2, 2);
    }
    for (i = 0; i < COLUMNS; i++) {
        CALL(s32, (void *, s32, f32, f32), &self->base, SET_COLUMN_PLACE), i, 0.0f, 0.0f);
        CALL(void, (void *, s32, f32, f32), &self->base, SET_COLUMN_SIZE), i, 0.5f, 1.0f);
    }
}
