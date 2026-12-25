#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0012fb10(void *self);
/* Destructor of a box; bit 1 of the flags also runs the base class's. */
extern void av1_fn_0033f4a0(void *self, s32 flags);
extern u8 av1_g_00405408[];

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    Method first;
    Method destroy;
} ItemVtbl;

typedef struct {
    u8 pad_000[0x1a0];
    s32 vtbl;
    u8 pad_1a4[0xc];
} Box;

typedef struct {
    u8 pad_000[0x1a0];
    s32 vtbl;
    u8 pad_1a4[0x5c];
} Row;

typedef struct {
    u8 pad_000[0x1a0];
    s32 vtbl;
    u8 pad_1a4[0x3dc];
} Item;

typedef struct {
    Box base;
    Item items[12];
} ItemList;

typedef struct {
    Box base;
    u8 pad_01b0[0x10];
    Row rows[9];
    ItemList list;
    u8 pad_5770[0x10];
    Box title;
    Box arrows[2];
    Box tabs[2];
    Box counters[7];
    Box labels[5];
    Box names[20];
    Box icons[6];
    u8 pad_a010[0x20];
    Box cursor;
} Picker;

/* Calls the virtual destructor of an array element. */
static __inline__ void destroy_item(void *item, s32 vtbl) {
    const Method *method = &((const ItemVtbl *)PS2_PTR(vtbl))->destroy;
    PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)item + method->delta, 0);
}

/* Destroys a list: its items from the last one back, then its box. */
static __inline__ void destroy_list(ItemList *list) {
    if (PS2_ADDR(list->items)) {
        Item *item = list->items + 12;
        while (list->items != item) {
            item--;
            destroy_item(item, item->vtbl);
        }
    }
    av1_fn_0033f4a0(list, 2);
}

/* Destroys the level picker: closes it, then destroys its parts, last one first. */
void func_0012F840(Picker *self, s32 flags) {
    self->base.vtbl = PS2_ADDR(av1_g_00405408);
    av1_fn_0012fb10(self);
    av1_fn_0033f4a0(&self->cursor, 2);
    if (PS2_ADDR(self->icons)) {
        Box *item = self->icons + 6;
        while (self->icons != item) {
            item--;
            destroy_item(item, item->vtbl);
        }
    }
    if (PS2_ADDR(self->names)) {
        Box *item = self->names + 20;
        while (self->names != item) {
            item--;
            destroy_item(item, item->vtbl);
        }
    }
    av1_fn_0033f4a0(&self->labels[4], 2);
    av1_fn_0033f4a0(&self->labels[3], 2);
    av1_fn_0033f4a0(&self->labels[2], 2);
    av1_fn_0033f4a0(&self->labels[1], 2);
    av1_fn_0033f4a0(&self->labels[0], 2);
    if (PS2_ADDR(self->counters)) {
        Box *item = self->counters + 7;
        while (self->counters != item) {
            item--;
            destroy_item(item, item->vtbl);
        }
    }
    if (PS2_ADDR(self->tabs)) {
        Box *item = self->tabs + 2;
        while (self->tabs != item) {
            item--;
            destroy_item(item, item->vtbl);
        }
    }
    if (PS2_ADDR(self->arrows)) {
        Box *item = self->arrows + 2;
        while (self->arrows != item) {
            item--;
            destroy_item(item, item->vtbl);
        }
    }
    av1_fn_0033f4a0(&self->title, 2);
    destroy_list(&self->list);
    if (PS2_ADDR(self->rows)) {
        Row *item = self->rows + 9;
        while (self->rows != item) {
            item--;
            destroy_item(item, item->vtbl);
        }
    }
    av1_fn_0033f4a0(self, flags);
}
