#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 p);
extern void av1_fn_00380c84(s32 dst, s32 src, s32 len);
extern void av1_fn_00380d34(s32 dst, s32 src, s32 len);
extern void av1_fn_00380e38(s32 dst, s32 val, s32 len);

typedef struct {
    s32 v;
} __attribute__((packed)) Item;

/* Growable array of Item. */
typedef struct {
    s32 data;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 zero_new; /* 0x10 */
} ItemArray;

typedef struct {
    u8 pad00[0x20];
    u8 unique; /* 0x20: do not add an item twice */
    u8 pad21[0xf];
    s32 items; /* 0x30: ItemArray * */
} Owner;

#define ITEMS(o) ((ItemArray *)PS2_PTR((o)->items))

static __inline__ s32 item_count(ItemArray *arr) { return arr->count; }

/* A negative index means the last item, past the end means none. */
static __inline__ s32 *item_at(ItemArray *arr, s32 i) {
    if (i < 0) {
        i = arr->count - 1;
    } else if (i >= arr->count) {
        return 0;
    }
    return (s32 *)PS2_PTR(arr->data) + i;
}

/* Inserts item before position idx, growing the array when it is full. */
static __inline__ void items_insert(ItemArray *arr, s32 idx, Item *item) {
    s32 slot;
    s32 tail;
    if (arr->count == arr->capacity) {
        s32 used = idx * 4;
        s32 size = (idx + arr->grow) * 4;
        s32 data = av1_fn_0021d208(size);
        if (data == 0) {
            return;
        }
        if (arr->data != 0) {
            av1_fn_00380c84(data, arr->data, used);
            if (arr->data != 0) {
                av1_fn_0021d2b8(arr->data);
            }
        }
        arr->data = data;
        arr->capacity = arr->capacity + arr->grow;
        if (arr->zero_new != 0) {
            av1_fn_00380e38(data + used, 0, size - used);
        }
    }
    slot = arr->data + idx * 4;
    tail = arr->count - idx;
    if (tail != 0) {
        av1_fn_00380d34(slot + 4, slot, tail * 4);
    }
    *(Item *)PS2_PTR(slot) = *item;
    arr->count = arr->count + 1;
}

/* Appends value to the owner's list; with unique set, only if it is not there yet. */
void func_0022F380(Owner *self, s32 value) {
    Item item;
    ItemArray *arr;
    if (self->unique) {
        s32 i;
        for (i = 0; i < item_count(ITEMS(self)); i++) {
            if (value == *item_at(ITEMS(self), i)) {
                return;
            }
        }
    }
    item.v = value;
    arr = ITEMS(self);
    items_insert(arr, arr->count, &item);
}
