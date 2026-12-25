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

/* The game's vector class, passed by value. */
class Vector {
public:
    ps2_u128 v;
    operator ps2_u128() const { return v; }
};

typedef struct {
    s32 list_previous; /* the next free one while it is in the pool */
    s32 list_next;
    u8 pad008[0x1f8];
} Effect;

/* Objects of one size, allocated a block at a time. */
typedef struct {
    s32 free;       /* first free Effect */
    s32 block_size; /* objects per block, 0 for a pool that cannot grow */
    s32 blocks;     /* Array of the blocks */
} Pool;

typedef struct {
    s32 first;
    s32 last;
    s32 field_08;
    s32 count;
} List;

/* The effects in use, and the pool they come from. */
typedef struct {
    List list;
    Pool pool;
} EffectList;

typedef struct {
    u8 pad00[0x1c];
    EffectList effects;
    u8 pad38[8];
    u8 enabled;
} Effects;

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 memory);
extern void *av1_fn_00380c84(void *dst, const void *src, u32 size);
extern void *av1_fn_00380d34(void *dst, const void *src, u32 size);
extern void *av1_fn_00380e38(void *dst, s32 value, u32 size);
extern void *av1_fn_0014c2b8(void *effect);
extern void av1_fn_0014c358(void *effect, s32 kind, ps2_u128 start, ps2_u128 end, ps2_u128 color, s32 a5, void *effects, f32 size);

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
    s32 block = av1_fn_0021d208(count * sizeof(Effect));
    Effect *effect, *first, *last;
    u32 i;
    if (block == 0) return 0;
    if (!array_add((Array *)PS2_PTR(pool->blocks), (const Entry *)&block)) return 0;
#if !defined(__mips__)
    first = last = (Effect *)PS2_PTR(block); /* the game leaves them unset for an empty block */
#endif
    for (i = 0, effect = (Effect *)PS2_PTR(block); i < count; i++) {
        if (i == 0) first = effect;
        if (i == count - 1) last = effect;
        effect->list_previous = PS2_ADDR(effect + 1);
        effect++;
    }
    last->list_previous = pool->free;
    pool->free = PS2_ADDR(first);
    return 1;
}

static __inline__ Effect *pool_take(Pool *pool) {
    Effect *effect;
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
    effect = (Effect *)PS2_PTR(pool->free);
    pool->free = effect->list_previous;
    return effect;
}

/* Puts an object at the end of a list. */
static __inline__ void list_append(List *list, Effect *item) {
    if (list->first == 0) {
        list->last = PS2_ADDR(item);
        list->first = PS2_ADDR(item);
        item->list_next = 0;
        item->list_previous = 0;
    } else {
        item->list_next = 0;
        item->list_previous = list->last;
        ((Effect *)PS2_PTR(list->last))->list_next = PS2_ADDR(item);
        list->last = PS2_ADDR(item);
    }
    list->count++;
}

/* Takes an effect from the pool and lists it. */
static __inline__ Effect *effect_new(EffectList *effects) {
    Effect *memory = pool_take(&effects->pool);
    Effect *effect = 0;
    if (memory) effect = (Effect *)av1_fn_0014c2b8(memory);
    if (effect) list_append(&effects->list, effect);
    return effect;
}

/* Starts an effect; 0 if they are off or there is no memory. */
Effect *func_0014DF00(Effects *self, s32 kind, Vector start, Vector end, Vector color, s32 a5, f32 size) {
    Effect *effect;
    if (!self->enabled) return 0;
    effect = effect_new(&self->effects);
    if (effect) av1_fn_0014c358(effect, kind, start, end, color, a5, self, size);
    return effect;
}

}
