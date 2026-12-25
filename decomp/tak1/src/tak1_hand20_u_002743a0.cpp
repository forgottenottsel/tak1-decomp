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
    s32 next; /* TireTrack, while it is free */
    u8 pad004[0x70];
    s32 number;
    u8 pad078[0x90];
} TireTrack;

/* Objects of one size, allocated a block at a time. */
typedef struct {
    s32 free;       /* first free TireTrack */
    s32 block_size; /* objects per block, 0 for a pool that cannot grow */
    s32 blocks;     /* Array of the blocks */
} Pool;

typedef struct {
    Pool pool;
    u8 pad0c[8];
    s32 left; /* how many more may be handed out */
    s32 last_number;
} TireTracks;

extern u8 av1_g_00410048[]; /* method table */
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 memory);
extern void *av1_fn_00273348(void *track);
extern void av1_fn_00274810(void *self);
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
    s32 block = av1_fn_0021d208(count * sizeof(TireTrack));
    TireTrack *track, *first, *last;
    u32 i;
    if (block == 0) return 0;
    if (!array_add((Array *)PS2_PTR(pool->blocks), (const Entry *)&block)) return 0;
#if !defined(__mips__)
    first = last = (TireTrack *)PS2_PTR(block); /* the game leaves them unset for an empty block */
#endif
    for (i = 0, track = (TireTrack *)PS2_PTR(block); i < count; i++) {
        if (i == 0) first = track;
        if (i == count - 1) last = track;
        track->next = PS2_ADDR(track + 1);
        track++;
    }
    last->next = pool->free;
    pool->free = PS2_ADDR(first);
    return 1;
}

static __inline__ TireTrack *pool_take(Pool *pool) {
    TireTrack *track;
    if (pool->blocks == 0) {
        s32 count = pool->block_size;
        if (count == 0) {
            pool->blocks = PS2_ADDR(PS2_NEW Array(1, 0));
        } else {
            pool->blocks = PS2_ADDR(PS2_NEW Array(8, 4));
        }
        pool_add_block(pool, count);
    }
    if (pool->free == 0 && (pool->block_size == 0 || !pool_add_block(pool, pool->block_size))) return 0;
    track = (TireTrack *)PS2_PTR(pool->free);
    pool->free = track->next;
    return track;
}

static __inline__ TireTrack *track_new(Pool *pool) {
    TireTrack *track = pool_take(pool);
    if (track) {
        av1_fn_00273348(track);
        track->next = PS2_ADDR(av1_g_00410048);
        return track;
    }
    return 0;
}

/* Hands out a new tire track, or 0 if there is no memory for one. */
TireTrack *func_002743A0(TireTracks *self) {
    TireTrack *track;
    if (self->left <= 0) av1_fn_00274810(self);
    track = track_new(&self->pool);
    if (track) {
        track->number = ++self->last_number;
        self->left--;
    }
    return track;
}

}
