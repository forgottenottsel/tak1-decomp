#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_s9w17s4_fn_00350a78(const s32 *item); /* has it finished? */
extern void av1_s9w17s4_fn_0034e340(void *a0);
extern void av1_s9w17s4_fn_00354258(s32 a0);
}

/* An entry of a virtual table: what to add to the object's address, and the method. */
typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

/* What the owner plays on. */
typedef struct {
    u8 pad000[0x20];
    s32 methods; /* 0x20: Method[] */
} Device;

/* An entry of a two-way list. */
typedef struct {
    u8 pad00[0x34];
    s32 prev;    /* 0x34: Item */
    s32 next;    /* 0x38: Item */
    s32 methods; /* 0x3c: Method[] */
} Item;

typedef struct {
    s32 head; /* 0x0: Item */
    s32 tail; /* 0x4: Item */
    u8 owns;  /* 0x8: removed items are deleted */
    s32 count; /* 0xc */
} List;

typedef struct {
    s32 data; /* 0x0: s32[] */
    s32 count;
} Array;

typedef struct {
    u8 pad000[0xc8];
    u8 part[0xb4]; /* 0x0c8 */
    s32 device;    /* 0x17c: Device */
    u8 pad180[4];
    s32 channels;  /* 0x184: Array */
    u8 pad188[0x3c];
    List items;    /* 0x1c4 */
} Owner;

#define ITEM(address) ((Item *)PS2_PTR(address))

static __inline__ void device_unknown_50(Device *device) {
    const Method *method = &((const Method *)PS2_PTR(device->methods))[10];
    PS2_CALLFN(void, (s32), method->fn)(PS2_ADDR(device) + method->delta);
}
static __inline__ void item_update(Item *item) {
    const Method *method = &((const Method *)PS2_PTR(item->methods))[4];
    PS2_CALLFN(void, (s32), method->fn)(PS2_ADDR(item) + method->delta);
}
static __inline__ void item_delete(Item *item) {
    if (item != 0) {
        const Method *method = &((const Method *)PS2_PTR(item->methods))[5];
        PS2_CALLFN(void, (s32, s32), method->fn)(PS2_ADDR(item) + method->delta, 3);
    }
}

static __inline__ void list_remove(List *list, Item *item) {
    if (list->head == PS2_ADDR(item)) {
        list->head = item->next;
    } else {
        ITEM(item->prev)->next = item->next;
    }
    if (list->tail == PS2_ADDR(item)) {
        list->tail = item->prev;
    } else {
        ITEM(item->next)->prev = item->prev;
    }
    if (list->owns != 0) {
        item_delete(item);
    } else {
        item->prev = 0;
        item->next = 0;
    }
    list->count--;
}

/* Slot of an element; a negative index means the last one. */
static __inline__ s32 *array_at(Array *array, s32 index) {
    if (index < 0) {
        index = array->count - 1;
    } else if (index >= array->count) {
        return 0;
    }
    return &((s32 *)PS2_PTR(array->data))[index];
}

/* Updates everything the owner plays and drops the items that have finished. */
extern "C" void av1_s9w17s4_0034b330(void *object) {
    Owner *self = (Owner *)object;
    Item *item;
    s32 count;
    s32 i;
    if (self->device == 0) return;
    device_unknown_50((Device *)PS2_PTR(self->device));
    av1_s9w17s4_fn_0034e340(self);
    av1_s9w17s4_fn_0034e340(self->part);
    item = ITEM(self->items.head);
    while (item != 0) {
        Item *next = ITEM(item->next);
        item_update(item);
        if (av1_s9w17s4_fn_00350a78((const s32 *)item) != 0) list_remove(&self->items, item);
        item = next;
    }
    count = ((Array *)PS2_PTR(self->channels))->count;
    for (i = 0; i < count; i++) {
        av1_s9w17s4_fn_00354258(*array_at((Array *)PS2_PTR(self->channels), i));
    }
}
