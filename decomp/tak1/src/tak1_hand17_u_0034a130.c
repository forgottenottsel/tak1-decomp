#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_00380c84(s32 to, s32 from, s32 size);
extern void av1_fn_00380d34(s32 to, s32 from, s32 size);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);
extern s32 av1_fn_0034b530(void *a0);
extern s32 av1_fn_003523f0(s32 a0);
extern s32 av1_fn_00354ca0(void *node, s32 a1, s32 a2, s32 a3, s32 t0);
extern s32 av1_fn_0034ae90(void *arg0);
extern s32 av1_fn_0034ae50(void *a0);
extern void av1_fn_002174f0(u8 *format, ...);
extern u8 av1_g_00419ac8[];
extern u8 av1_g_00419aa0[];
extern u8 av1_g_0042b9a0[];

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
    s32 next;       /* 0x00: Node */
    u8 pad_04[0x74];
} Node;

/* Hands out nodes from blocks of a fixed size. */
typedef struct {
    s32 free;       /* 0x00: Node: the first free one */
    s32 step;       /* 0x04: nodes in a block */
    s32 blocks;     /* 0x08: PtrList */
} Pool;

typedef struct { u8 bytes[4]; } Item;

typedef struct {
    u8 pad_000[0x17c];
    s32 bank;            /* 0x17c */
    u8 pad_180[4];
    s32 sounds;          /* 0x184: PtrList of Node */
    u8 pad_188[4];
    s32 streams;         /* 0x18c: PtrList of Node */
    u8 pad_190[4];
    Pool sound_pool;     /* 0x194 */
    u8 pad_1a0[4];
    Pool sound3d_pool;   /* 0x1a4 */
    u8 pad_1b0[4];
    Pool stream_pool;    /* 0x1b4 */
} Mixer;

/* Inserts an item, growing the array first when it is full. Returns 0 when there is no memory. */
static __inline__ u8 list_insert(PtrList *list, s32 index, const Item *item) {
    s32 slot;
    s32 after;
    if (list->count == list->capacity) {
        s32 old_size = index * 4;
        s32 new_size = (index + list->grow) * 4;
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

/* Adds an address at the end. */
static __inline__ u8 list_add(PtrList *list, s32 address) {
    return list_push(list, (const Item *)(const void *)&address);
}

static __inline__ s32 list_create(s32 capacity, s32 grow) {
    PtrList *list = (PtrList *)PS2_PTR(av1_fn_0021d158(sizeof(PtrList)));
    list->items = av1_fn_0021d208(capacity * 4);
    list->capacity = capacity;
    list->count = 0;
    list->grow = grow;
    list->clear = 0;
    list->flag11 = 0;
    return PS2_ADDR(list);
}

/* Adds one block of nodes to the pool and links them into its free list. */
static __inline__ u8 pool_add_block(Pool *pool, s32 count) {
    s32 memory = av1_fn_0021d208(count * (s32)sizeof(Node));
    Node *node, *first, *last;
    u32 i;
    if (memory == 0) return 0;
    if (!list_push((PtrList *)PS2_PTR(pool->blocks), (const Item *)(const void *)&memory)) return 0;
#if !defined(__mips__)
    first = last = (Node *)PS2_PTR(memory);
#endif
    for (i = 0, node = (Node *)PS2_PTR(memory); i < (u32)count; i++) {
        if (i == 0) first = node;
        if (i == (u32)count - 1) last = node;
        node->next = PS2_ADDR(node + 1);
        node++;
    }
    last->next = pool->free;
    pool->free = PS2_ADDR(first);
    return 1;
}

/* Takes a node from the pool; 0 when there is no memory. */
static __inline__ Node *pool_alloc(Pool *pool) {
    Node *node;
    if (pool->blocks == 0) {
        s32 count = pool->step;
        if (count == 0) {
            pool->blocks = list_create(1, 0);
        } else {
            pool->blocks = list_create(8, 4);
        }
        pool_add_block(pool, count);
    }
    if (pool->free == 0 && (pool->step == 0 || !pool_add_block(pool, pool->step))) return 0;
    node = (Node *)PS2_PTR(pool->free);
    pool->free = node->next;
    return node;
}

/* Adds a sound to the mixer and logs it. Returns whether there was room. */
s32 func_0034A130(Mixer *self, s32 name, s32 a2, s32 a3) {
    Node *node;
    s32 sound;
    if (av1_fn_0034b530(self) != 0) return 1;
    node = pool_alloc(&self->sound3d_pool);
    if (node == 0) return 0;
    sound = av1_fn_00354ca0(node, name, self->bank, a2, av1_fn_003523f0(a3));
    list_add((PtrList *)PS2_PTR(self->sounds), sound);
    av1_fn_002174f0(av1_g_00419ac8, name, a2, av1_fn_0034ae90(self), av1_fn_0034ae50(self),
                    av1_fn_0034ae90(self) > av1_fn_0034ae50(self) ? av1_g_00419aa0 : av1_g_0042b9a0);
    return 1;
}
