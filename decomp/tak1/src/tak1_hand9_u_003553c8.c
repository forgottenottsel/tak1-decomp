#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042bb54;
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_00380c84(s32 to, s32 from, s32 size);
extern void av1_fn_00380d34(s32 to, s32 from, s32 size);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

/* A growing array of pointers. */
typedef struct {
    s32 items;      /* 0x00 */
    s32 count;      /* 0x04 */
    s32 capacity;   /* 0x08 */
    s32 grow;       /* 0x0c */
    u8 clear;       /* 0x10: zero the new room when growing */
    u8 flag11;      /* 0x11 */
} PtrList;

typedef struct {
    s32 free;       /* 0x00: first free node */
    s32 step;       /* 0x04 */
    s32 blocks;     /* 0x08: PtrList * */
    u8 flag0c;      /* 0x0c */
} Pool;

typedef struct { u8 bytes[4]; } Item;

/* Inserts an item, growing the array first when it is full. Returns 0 when there is no memory. */
static __inline__ u8 list_insert(PtrList *list, s32 index, const Item *item) {
    s32 slot;
    s32 after;
    if (list->count == list->capacity) {
        s32 old_size = list->count * 4;
        s32 new_size = (list->count + list->grow) * 4;
        s32 items = av1_fn_0021d208(new_size);
        if (items == 0) return 0;
        if (list->items != 0) {
            av1_fn_00380c84(items, list->items, old_size);
            if (list->items != 0) av1_fn_0021d2b8(PS2_PTR(list->items));
        }
        list->items = items;
        list->capacity += list->grow;
        if (list->clear) av1_fn_00380e38(PS2_PTR(items + old_size), 0, (u32)(new_size - old_size));
    }
    slot = list->items + index * 4;
    after = list->count - index;
    if (after != 0) av1_fn_00380d34(slot + 4, slot, after * 4);
    *(Item *)PS2_PTR(slot) = *item;
    list->count++;
    return 1;
}

static __inline__ u8 list_push(PtrList *list, const Item *item) { return list_insert(list, list->count, item); }

/* Gives the pool an empty block list with room for `capacity` entries. */
static __inline__ void pool_create_blocks(Pool *pool, s32 capacity, s32 grow) {
    PtrList *list = (PtrList *)PS2_PTR(av1_fn_0021d158(sizeof(PtrList)));
    list->items = av1_fn_0021d208(capacity * 4);
    list->capacity = capacity;
    list->grow = grow;
    pool->blocks = PS2_ADDR(list);
    list->clear = 0;
    list->flag11 = 0;
    list->count = 0;
}

/* Memory for 256 nodes of 4 bytes. */
static __inline__ s32 pool_alloc_block(void) { return av1_fn_0021d208(0x400); }

/* Adds one block of 256 nodes to the pool and links them into its free list. */
static __inline__ void pool_add_block(Pool *pool) {
    s32 block = pool_alloc_block();
    if (block != 0 && list_push((PtrList *)PS2_PTR(pool->blocks), (const Item *)(const void *)&block)) {
        s32 node = block;
        s32 first, last;
        u32 i;
        for (i = 0; i < 0x100; i++) {
            if (i == 0) first = node;
            if (i == 0xff) last = node;
            *(s32 *)PS2_PTR(node) = node + 4;
            node += 4;
        }
        *(s32 *)PS2_PTR(last) = pool->free;
        pool->free = first;
    }
}

/* Creates the shared node pool with its first block. */
void func_003553C8(void) {
    Pool *pool = (Pool *)PS2_PTR(av1_fn_0021d158(sizeof(Pool)));
    pool->step = 8;
    pool->free = 0;
    pool->flag0c = 0;
    pool_create_blocks(pool, 8, 4);
    pool_add_block(pool);
    av1_gp_0042bb54 = PS2_ADDR(pool);
}
