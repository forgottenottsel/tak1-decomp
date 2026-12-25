#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A virtual function, as the game's compiler stores it. */
typedef struct { s16 this_offset; s16 index; s32 function; } Method;

typedef struct {
    u8 pad000[0x2c];
    f32 width;          /* 0x02c */
    f32 height;         /* 0x030 */
    u8 pad034[0xc];
    ps2_u128 unknown40[4];  /* somewhere in here a quadword makes widgets 16-byte aligned */
    u8 pad080[0x120];
    s32 methods;        /* 0x1a0 */
    u8 pad1a4[0xc];
} Widget;

typedef struct {
    Widget base;
    u8 pad1b0[0x1c0];
    u8 caption[0x200];  /* 0x370 */
    f32 x_scale;        /* 0x570: 0 means 1 */
    f32 y_scale;
    u8 pad578[8];
} Cell;

enum { CELLS = 12 };

typedef struct {
    Widget base;
    Cell cells[CELLS];  /* 0x01b0 */
    u8 stacked;         /* 0x43b0: the cells place themselves */
} Row;

typedef struct { f32 width, height; } Size;

enum { SET_SIZE = 16, SET_PLACE = 20, SET_SCALE = 24, SET_PIVOT = 28, WIDTH = 64, HEIGHT = 65 };

extern f32 av1_fn_00345818(void *caption);
extern void av1_fn_00341d70(void *self);

#define METHOD(widget, i) (((const Method *)PS2_PTR((widget)->base.methods))[i])
#define GET(widget, i) PS2_CALLFN(f32, (void *), METHOD(widget, i).function)((u8 *)(widget) + METHOD(widget, i).this_offset)
#define SET(widget, i, a, b) PS2_CALLFN(void, (void *, f32, f32), METHOD(widget, i).function)((u8 *)(widget) + METHOD(widget, i).this_offset, a, b)

/* The game compares sizes, which are never negative, by their bits. */
static __inline__ s32 bits(f32 f) { union { f32 f; s32 i; } u; u.f = f; return u.i; }

/* Spreads the cells that have a size over the width of the row, shrinking them if they do not fit. */
void func_00336368(Row *self) {
    Size sizes[CELLS];
    f32 total = 0.0f, tallest = 0.0f, x_ratio = 1.0f, y_ratio = 1.0f;
    f32 room, middle, gap, x;
    s32 count = 0;
    u32 i;

    for (i = 0; i < CELLS; i++) {
        sizes[i].width = GET(&self->cells[i], WIDTH) + 6.0f;
        sizes[i].height = GET(&self->cells[i], HEIGHT);
        if (bits(sizes[i].width) > 0 && bits(sizes[i].height) > 0) {
            count++;
            if (sizes[i].height > tallest) tallest = sizes[i].height;
            total += sizes[i].width;
        }
    }
    if (bits(self->base.width) == 0) self->base.width = total;
    if (bits(self->base.height) == 0) self->base.height = tallest;
    if (bits(total) > bits(self->base.width))
        x_ratio = self->base.width / total;
    if (bits(tallest) > bits(self->base.height))
        y_ratio = self->base.height / tallest;
    room = self->base.width - total;
    gap = 0.0f;
    if (count >= 3 && bits(room) > 0)
        gap = room / (count - 1);
    middle = self->base.height * 0.5f;
    x = 0.0f;
    if (count == 2) {
        x = room * 0.33f;
        gap = x;
    } else if (count == 1) {
        x = room * 0.5f;
    }
    for (i = 0; i < CELLS; i++) {
        f32 x_scale = self->cells[i].x_scale, y_scale = self->cells[i].y_scale;
        if (x_scale == 0.0f) x_scale = 1.0f;
        if (y_scale == 0.0f) y_scale = 1.0f;
        if (!self->stacked) {
            if (bits(sizes[i].width) > 0 && bits(sizes[i].height) > 0) {
                x += sizes[i].width * 0.5f;
                SET(&self->cells[i], SET_SIZE, sizes[i].width, tallest);
                SET(&self->cells[i], SET_PLACE, x * x_ratio, middle * y_ratio);
                SET(&self->cells[i], SET_SCALE, x_ratio * x_scale, y_ratio * y_scale);
                SET(&self->cells[i], SET_PIVOT, 0.5f, 0.5f);
                x = x + sizes[i].width * 0.5f + gap;
            }
        } else {
            const Method *place;
            SET(&self->cells[i], SET_SIZE, sizes[i].width, tallest);
            place = &METHOD(&self->cells[i], SET_PLACE);
            PS2_CALLFN(void, (void *, f32, f32), place->function)((u8 *)&self->cells[i] + place->this_offset,
                GET(&self->cells[i], WIDTH) * (av1_fn_00345818(self->cells[i].caption) * -0.5f), 0.0f);
            SET(&self->cells[i], SET_SCALE, x_scale, y_scale);
            SET(&self->cells[i], SET_PIVOT, 0.0f, 0.0f);
        }
    }
    av1_fn_00341d70(self);
}
