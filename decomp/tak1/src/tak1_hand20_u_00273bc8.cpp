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
    u8 field_0c;
} Pool;

/* A list that may own its entries. */
struct Children {
    s32 entries; /* Array */
    s32 owned;
};

typedef struct {
    Pool pool;
    s32 field_10;
    s32 left; /* how many more may be handed out */
    s32 last_number;
    Children children;
    f32 field_24;
    u8 field_28;
} TireTracks;

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 memory);
extern void av1_fn_00274000(void *self, s32 left);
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

static __inline__ void children_init(Children *children, s32 room, s32 step) {
    children->entries = PS2_ADDR(PS2_NEW Array(room, step));
    children->owned = 1;
}

static __inline__ void pool_init(Pool *pool, s32 block_size, s32 first_block) {
    pool->free = 0;
    pool->block_size = block_size;
    pool->field_0c = 0;
    if (block_size == 0) {
        pool->blocks = PS2_ADDR(PS2_NEW Array(1, 0));
    } else {
        pool->blocks = PS2_ADDR(PS2_NEW Array(8, 4));
    }
    if (first_block) pool_add_block(pool, first_block);
}

/* Sets up the tire tracks: a pool with a first block of 256, 16 more at a time. */
TireTracks *func_00273BC8(TireTracks *self) {
    pool_init(&self->pool, 16, 256);
    children_init(&self->children, 1, 8);
    self->field_28 = 1;
    self->field_10 = 0;
    self->left = 0;
    self->last_number = 0;
    av1_fn_00274000(self, 1000);
    self->field_24 = 100.0f;
    return self;
}

}
