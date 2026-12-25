#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(void *p);
extern const void *av1_fn_002c4608(s32 a, s32 b, s32 c, s32 d);
extern void *av1_fn_00380c84(void *dst, const void *src, s32 size);
extern void *av1_fn_00380d34(void *dst, const void *src, s32 size);
extern void *av1_fn_00380e38(void *dst, s32 value, s32 size);

typedef struct { s32 a, b; } Pair;

/* A growing array of pairs. */
typedef struct {
    s32 items;    /* 0x00 */
    s32 count;    /* 0x04 */
    s32 capacity; /* 0x08 */
    s32 grow;     /* 0x0c */
    u8 clear;     /* 0x10: zero the new room */
} PairArray;

#define ITEMS(array) ((Pair *)PS2_PTR((array)->items))

/* Puts a pair at `index`, moving the ones after it up; the array grows by `grow` pairs when it is full. */
static __inline__ void array_insert(PairArray *array, s32 index, const Pair *value) {
    Pair *at;
    s32 after;
    if (index == array->capacity) {
        s32 old_size = index * (s32)sizeof(Pair);
        s32 new_size = (index + array->grow) * (s32)sizeof(Pair);
        u8 *items = (u8 *)av1_fn_0021d208(new_size);
        if (!items) return;
        if (array->items) {
            av1_fn_00380c84(items, ITEMS(array), old_size);
            if (array->items) av1_fn_0021d2b8(ITEMS(array));
        }
        array->items = PS2_ADDR(items);
        array->capacity += array->grow;
        if (array->clear) av1_fn_00380e38(items + old_size, 0, new_size - old_size);
    }
    at = ITEMS(array) + index;
    after = array->count - index;
    if (after != 0) av1_fn_00380d34(at + 1, at, after * (s32)sizeof(Pair));
    *at = *value;
    array->count++;
}

/* Looks a pair up and appends a copy of it; returns its index, or 0 when it was not found. */
s32 func_0026AA18(PairArray *self, s32 a, s32 b) {
    const Pair *found = (const Pair *)av1_fn_002c4608(a, b, 0, 0);
    Pair pair;
    if (!found) return 0;
    pair = *found;
    array_insert(self, self->count, &pair);
    return self->count - 1;
}
