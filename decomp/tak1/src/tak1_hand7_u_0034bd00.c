#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d348(void *p);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct {
    u8 pad00[0x4c];
    s32 buffer; /* 0x4c */
} Item;

/* Growable array of Item. */
typedef struct {
    s32 data;
    s32 count;
    s32 capacity;
    s32 pad0c;
    u8 zero_on_clear; /* 0x10 */
} ItemArray;

typedef struct {
    u8 pad00[0xb4];
    ItemArray items; /* 0xb4 */
} Owner;

/* A negative index means the last item, past the end means none. */
static __inline__ Item *item_at(ItemArray *arr, s32 i) {
    if (i < 0) {
        i = arr->count - 1;
    } else if (i >= arr->count) {
        return 0;
    }
    return (Item *)PS2_PTR(arr->data) + i;
}

static __inline__ s32 item_count(ItemArray *arr) { return arr->count; }

static __inline__ void items_clear(ItemArray *arr) {
    if (arr->zero_on_clear && arr->data != 0) {
        av1_fn_00380e38(PS2_PTR(arr->data), 0, arr->capacity * sizeof(Item));
    }
    arr->count = 0;
}

/* Frees the buffer of every item, then empties the array. */
void func_0034BD00(Owner *self) {
    s32 i;
    for (i = 0; i < item_count(&self->items); i++) {
        s32 buffer = item_at(&self->items, i)->buffer;
        if (buffer != 0) {
            av1_fn_0021d348(PS2_PTR(buffer));
        }
    }
    items_clear(&self->items);
}
