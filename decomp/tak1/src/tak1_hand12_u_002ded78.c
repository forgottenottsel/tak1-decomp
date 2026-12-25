#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00414320[]; /* PoolTable */
extern void av1_fn_0021d2b8(void *block);

typedef struct {
    s16 delta;
    s16 pad;
    s32 fn;
} RemoveSlot;

typedef struct {
    s16 delta;
    s16 pad;
    s32 fn;
} DestroySlot;

typedef struct {
    u8 pad_00[0x10];
    RemoveSlot remove;   /* 0x10 */
} ListTable;

typedef struct {
    u8 pad_00[0x38];
    DestroySlot destroy; /* 0x38 */
} ItemTable;

typedef struct {
    u8 pad_00[0x30];
    s32 vt; /* 0x30 */
    u8 pad_34[0x74];
    s32 users;           /* 0xa8 */
    u8 shared;           /* 0xac */
} Item;

typedef struct {
    s32 item;          /* 0x00 */
} Node;

typedef struct {
    s32 first;         /* 0x00 */
    s32 list; /* 0x04 */
    s32 vt;      /* 0x08 */
} Pool;

/* True when the item is counted and nobody uses it any more. */
static __inline__ u8 item_is_unused(const Item *item) {
    if (!item->shared) {
        return 0;
    }
    return item->users == 0;
}

/* Destructor: takes every item off the list and destroys those that nobody uses. */
void func_002DED78(Pool *self, s32 mode) {
    self->vt = PS2_ADDR(av1_g_00414320);
    while (self->first != 0) {
        const ListTable **list = (const ListTable **)PS2_PTR(self->list);
        Node *node = (Node *)PS2_PTR(self->first);
        Item *item = (Item *)PS2_PTR(node->item);
        PS2_CALLFN(s32, (void *self, void *item), (*list)->remove.fn)((u8 *)(void *)list + (*list)->remove.delta, node);
        if (item_is_unused(item)) {
            if (item != 0) {
                PS2_CALLFN(void, (void *self, s32 mode), ((const ItemTable *)PS2_PTR(item->vt))->destroy.fn)((u8 *)item + ((const ItemTable *)PS2_PTR(item->vt))->destroy.delta, 3);
            }
        }
    }
    if (mode & 1) {
        av1_fn_0021d2b8(self);
    }
}
