#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {

/* A list entry: an address, not necessarily aligned. */
typedef struct {
    s32 address;
} __attribute__((packed)) Entry;

struct Array {
    s32 data;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 clear;
    u8 unique;
    Array(s32 room, s32 step) {
        data = PS2_ADDR(PS2_NEW Entry[room]);
        count = 0;
        capacity = room;
        grow = step;
        clear = 0;
        unique = 0;
    }
};

/* A list that may own its entries. */
struct Children {
    s32 entries; /* Array */
    s32 owned;
};

typedef struct {
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
} Rect;

typedef struct {
    Rect area;
    f32 cell_size;
    f32 cells_per_unit;
    s32 columns;
    s32 rows;
    Children entries;
    s32 field_28;
    u8 field_2c;
    u8 pad2d[3];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3c;
} Grid;

static __inline__ void children_init(Children *children, s32 room, s32 step) {
    children->entries = PS2_ADDR(PS2_NEW Array(room, step));
    children->owned = 1;
}

static __inline__ void rect_set(Rect *rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static __inline__ void swap(f32 *a, f32 *b) {
    f32 old = *a;
    *a = *b;
    *b = old;
}

static __inline__ void rect_order(Rect *rect) {
    if (rect->left > rect->right) swap(&rect->right, &rect->left);
    if (rect->top > rect->bottom) swap(&rect->bottom, &rect->top);
}

static __inline__ f32 larger(f32 a, f32 b) { return a < b ? b : a; }

/* Divides an area into square cells, no more than most either way. */
Grid *func_00365210(Grid *self, const Rect *area, s32 most, f32 cell_size) {
    f32 width;
    f32 height;
    children_init(&self->entries, 8, 8);
    rect_set(&self->area, area->left, area->top, area->right, area->bottom);
    rect_order(&self->area);
    width = self->area.right - self->area.left;
    height = self->area.bottom - self->area.top;
    self->cell_size = cell_size;
    self->cells_per_unit = 1.0f / cell_size;
    self->columns = (s32)(width * self->cells_per_unit) + 1;
    self->rows = (s32)(height * self->cells_per_unit) + 1;
    if (self->columns > most || self->rows > most) {
        f32 part = 1.0f / (f32)most;
        self->cell_size = larger(width * part, height * part);
        self->cells_per_unit = 1.0f / self->cell_size;
        self->columns = (s32)(width * self->cells_per_unit) + 1;
        self->rows = (s32)(height * self->cells_per_unit) + 1;
    }
    self->field_2c = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3c = 0;
    self->field_28 = 0;
    return self;
}

}
