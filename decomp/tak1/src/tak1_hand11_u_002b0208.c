#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00441148[]; /* ItemPool */
extern void av1_fn_0021f030(void *list, void *context);
extern void av1_fn_0021f078(void *list, void *items, s32 count, s32 size);
extern void av1_fn_002b1480(void *item, s32 slot);

typedef struct {
    s32 next;        /* 0x00: Item */
    u8 pad_04[0x14];
    s32 count;       /* 0x18 */
    u8 pad_1c[0x84];
    s32 handle;      /* 0xa0 */
    u8 pad_a4[0xc];
} Item;

typedef struct {
    s32 first;       /* 0x00: Item */
    s32 last;
    s32 count;
} ItemList;

typedef struct {
    s32 items;       /* 0x00: Item[] */
    ItemList unused; /* 0x04 */
    ItemList used;   /* 0x10 */
    u8 pad_1c[4];
    s32 capacity;    /* 0x20 */
    u8 ready;        /* 0x24 */
} ItemPool;

#define POOL ((ItemPool *)(void *)av1_g_00441148)

static __inline__ void item_clear(Item *item) {
    s32 i;
    for (i = 0; i < item->count; i++) {
        av1_fn_002b1480(item, i);
    }
}

/* Empties every item in use and makes the whole pool available again. */
void func_002B0208(void) {
    Item *item;
    for (item = (Item *)PS2_PTR(POOL->used.first); item != 0; item = (Item *)PS2_PTR(item->next)) {
        item_clear(item);
    }
    av1_fn_0021f030(&POOL->unused, 0);
    av1_fn_0021f078(&POOL->unused, PS2_PTR(POOL->items), POOL->capacity, sizeof(Item));
    av1_fn_0021f030(&POOL->used, 0);
    for (item = (Item *)PS2_PTR(POOL->unused.first); item != 0; item = (Item *)PS2_PTR(item->next)) {
        item->handle = 0;
    }
    POOL->ready = 1;
}
