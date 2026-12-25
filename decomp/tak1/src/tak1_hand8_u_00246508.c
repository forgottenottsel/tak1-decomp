#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d348(s32 mem);

typedef struct {
    f32 min_x, min_y, max_x, max_y;
} Rect;

#define ITEM_SIZE 0x5c

/* Quadtree node. */
typedef struct {
    Rect bounds;
    s32 child[4];
    s32 items;
    u32 item_count;
} Node;

typedef struct {
    s32 base;
    s32 pad_04[2];
    u32 used;
    s32 pad_10;
    u32 size;
} Arena;

/* Growing array of pointers, kept in an arena or on the heap. */
typedef struct {
    s32 arena;
    s32 pad_04;
    u32 mark;
    u32 mark_end;
    s32 pad_10[4];
    s32 step;
    s32 count;
    s32 capacity;
    s32 data;
} Array;

static __inline__ s32 rects_overlap(const Rect *a, const Rect *b) {
    s32 overlap = 0;
    if (a->max_x >= b->min_x && a->min_x <= b->max_x && a->min_y <= b->max_y && a->max_y >= b->min_y) {
        overlap = 1;
    }
    return overlap;
}

/* Takes size bytes, rounded up to 16, from the arena; returns their address, or 0 when it is full. */
static __inline__ s32 arena_alloc(Arena *arena, s32 size, Array *owner) {
    s32 odd = size & 0xf;
    u32 start;
    u32 end;
    if (odd != 0) {
        size += 0x10 - odd;
    }
    start = arena->used;
    end = start + size;
    if (end >= arena->size) return 0;
    arena->used = end;
    owner->mark = end;
    owner->mark_end = arena->used;
    return arena->base + start;
}

static __inline__ s32 array_grow_arena(Array *array, s32 extra) {
    if (arena_alloc((Arena *)PS2_PTR(array->arena), extra * 4, array) == 0) return 0;
    array->capacity += extra;
    return 1;
}

static __inline__ s32 array_grow_heap(Array *array, s32 extra) {
    s32 grow = array->step;
    s32 old;
    s32 capacity;
    s32 data;
    s32 i;

    while (grow < extra) {
        grow += array->step;
    }
    capacity = array->capacity + grow;
    data = av1_fn_0021d208(capacity * 4);
    if (data == 0) return 0;
    old = array->capacity;
    if (old > 0) {
        const s32 *src = (const s32 *)PS2_PTR(array->data);
        s32 *dst = (s32 *)PS2_PTR(data);
        for (i = old; i != 0; i--) {
            *dst++ = *src++;
        }
    }
    if (array->data != 0) {
        av1_fn_0021d348(array->data);
    }
    array->data = data;
    array->capacity = capacity;
    return 1;
}

static __inline__ s32 array_reserve(Array *array, s32 extra) {
    if (array->arena == 0) {
        return (u8)array_grow_heap(array, extra);
    }
    return (u8)array_grow_arena(array, extra);
}

/* Makes room for more entries at the end; returns the first, or NULL when there is no memory. */
static __inline__ s32 *array_add(Array *array, s32 count) {
    s32 missing = count + array->count - array->capacity;
    s32 *first;
    if (missing > 0 && !array_reserve(array, missing)) return NULL;
    first = (s32 *)PS2_PTR(array->data) + array->count;
    array->count += count;
    return first;
}

/* Collects pointers to the items of every node whose area overlaps the given one. */
void func_00246508(Node *node, Array *found, const Rect *area) {
    if ((u8)rects_overlap(&node->bounds, area)) {
        if (node->item_count != 0) {
            s32 *out = array_add(found, node->item_count);
            u32 i;
            if (out == NULL) return;
            for (i = 0; i < node->item_count; i++) {
                *out++ = node->items + i * ITEM_SIZE;
            }
        }
        if (node->child[0] != 0) func_00246508((Node *)PS2_PTR(node->child[0]), found, area);
        if (node->child[1] != 0) func_00246508((Node *)PS2_PTR(node->child[1]), found, area);
        if (node->child[2] != 0) func_00246508((Node *)PS2_PTR(node->child[2]), found, area);
        if (node->child[3] != 0) func_00246508((Node *)PS2_PTR(node->child[3]), found, area);
    }
}
