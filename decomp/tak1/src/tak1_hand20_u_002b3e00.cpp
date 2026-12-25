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
    u8 field_11;
    Array(s32 room, s32 step) {
        data = PS2_ADDR(PS2_NEW Entry[room]);
        capacity = room;
        count = 0;
        grow = step;
        clear = 0;
        field_11 = 0;
    }
};

typedef struct {
    s32 next; /* Link, while it is free */
    u8 pad04[0xac];
} Link;

/* Objects of one size, allocated a block at a time. */
typedef struct {
    s32 free;       /* first free Link */
    s32 block_size; /* objects per block, 0 for a pool that cannot grow */
    s32 blocks;     /* Array of the blocks */
    u8 field_0c;
} Pool;

typedef struct {
    s32 first;
    s32 last;
    u8 sorted;
    u8 pad09[3];
    s32 count;
} List;

/* A list with its own pool of links. */
struct PooledList {
    List list;
    Pool pool;
    PooledList(s32 room);
};

typedef struct {
    s32 handle;
    u8 pad04[4];
    s16 generation;
    u8 pad0a[0x82];
} Effect;

typedef struct {
    u8 free[12]; /* list of effects */
    u8 used[12]; /* list of effects */
    s32 effects; /* Effect */
    s32 field_1c;
    s32 effect_count;
    s32 link_count;
    s32 list; /* PooledList */
    u8 totals[0x28];
    u8 pad54[0x54];
} System;

extern u8 av1_g_00441550[]; /* System */
extern s32 av1_fn_0021ca78(s32 size, s32 alignment, s32 flags);
extern void av1_fn_0021f030(void *list, s32 link_at);
extern void av1_fn_0021f078(void *list, void *first, s32 count, s32 size);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 memory);
extern void *av1_fn_00380c84(void *dst, const void *src, u32 size);
extern void *av1_fn_00380d34(void *dst, const void *src, u32 size);
extern void *av1_fn_00380e38(void *dst, s32 value, u32 size);

static __inline__ u8 array_insert(Array *array, s32 at, const Entry *entry) {
    Entry *place;
    s32 after;
    if (array->count == array->capacity) {
        s32 old_size = at * sizeof(Entry);
        s32 new_size = (at + array->grow) * sizeof(Entry);
        s32 data = av1_fn_0021d208(new_size);
        if (data == 0) return 0;
        if (array->data) {
            av1_fn_00380c84(PS2_PTR(data), PS2_PTR(array->data), old_size);
            if (array->data) av1_fn_0021d2b8(array->data);
        }
        array->data = data;
        array->capacity += array->grow;
        if (array->clear) av1_fn_00380e38(PS2_PTR(data + old_size), 0, new_size - old_size);
    }
    place = (Entry *)PS2_PTR(array->data) + at;
    after = array->count - at;
    if (after) av1_fn_00380d34(place + 1, place, after * sizeof(Entry));
    *place = *entry;
    array->count++;
    return 1;
}

static __inline__ u8 array_add(Array *array, const Entry *entry) {
    return array_insert(array, array->count, entry);
}

static __inline__ u8 pool_add_block(Pool *pool, u32 count) {
    s32 block = av1_fn_0021d208(count * sizeof(Link));
    Link *link, *first, *last;
    u32 i;
    if (block == 0) return 0;
    if (!array_add((Array *)PS2_PTR(pool->blocks), (const Entry *)&block)) return 0;
#if !defined(__mips__)
    first = last = (Link *)PS2_PTR(block); /* the game leaves them unset for an empty block */
#endif
    for (i = 0, link = (Link *)PS2_PTR(block); i < count; i++) {
        if (i == 0) first = link;
        if (i == count - 1) last = link;
        link->next = PS2_ADDR(link + 1);
        link++;
    }
    last->next = pool->free;
    pool->free = PS2_ADDR(first);
    return 1;
}

/* Sets up a pool, with a first block unless that is empty. */
static __inline__ void pool_init(Pool *pool, s32 block_size, s32 first_block) {
    pool->block_size = block_size;
    pool->free = 0;
    pool->field_0c = 0;
    if (first_block == 0) {
        pool->blocks = 0;
        return;
    }
    if (pool->block_size == 0) {
        pool->blocks = PS2_ADDR(PS2_NEW Array(1, 0));
    } else {
        pool->blocks = PS2_ADDR(PS2_NEW Array(8, 4));
    }
    pool_add_block(pool, first_block);
}

inline PooledList::PooledList(s32 room) {
    list.last = 0;
    list.first = 0;
    list.sorted = 0;
    list.count = 0;
    pool_init(&pool, 0, room);
}

#define SYSTEM ((System *)(void *)av1_g_00441550)

/* Starts the effect system with room for the given numbers of effects and links. */
s32 func_002B3E00(s32 effect_count, s32 link_count) {
    Effect *effect;
    s32 i;
    av1_fn_00380e38(SYSTEM, 0, sizeof(System));
    if (effect_count == 0) return 1;
        SYSTEM->effect_count = effect_count;
        SYSTEM->link_count = link_count;
        SYSTEM->effects = av1_fn_0021ca78(effect_count * (s32)sizeof(Effect), 16, 0);
        av1_fn_0021f030(SYSTEM->free, 4);
        av1_fn_0021f078(SYSTEM->free, PS2_PTR(SYSTEM->effects), SYSTEM->effect_count, sizeof(Effect));
        av1_fn_0021f030(SYSTEM->used, 4);
        effect = (Effect *)PS2_PTR(SYSTEM->effects);
        for (i = 0; i < SYSTEM->effect_count; i++) {
            effect->handle = 0;
            effect->generation = 0;
            effect++;
        }
        SYSTEM->list = PS2_ADDR(PS2_NEW PooledList(link_count));
        ((PooledList *)PS2_PTR(SYSTEM->list))->pool.field_0c = 1;
        av1_fn_00380e38(SYSTEM->totals, 0, sizeof(SYSTEM->totals));
    return 1;
}

}
