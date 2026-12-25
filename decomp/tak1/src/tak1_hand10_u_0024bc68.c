#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0021d208(s32 bytes);
extern void av1_fn_0021d348(void *block);

typedef struct {
    s32 low;
    s32 high;
} Edge;

/* Memory that is handed out from the front and never given back. */
typedef struct {
    s32 base;
    u8 pad_04[8];
    u32 used;
    u8 pad_10[4];
    u32 size;
} Arena;

/* A growing array. Its memory comes from an arena, or from the heap when there is none. */
typedef struct {
    s32 arena;
    u8 pad_04[4];
    u32 end;
    u32 arena_used;
    u8 pad_10[0x10];
    s32 growth;
    s32 count;
    s32 capacity;
    s32 items;
} List;

/* Takes more memory from the arena; 0 when it is full. */
static __inline__ s32 arena_extend(List *list, Arena *arena, s32 bytes) {
    s32 odd = bytes & 15;
    u32 start;
    u32 end;
    if (odd != 0) bytes += 16 - odd;
    start = arena->used;
    end = start + bytes;
    if (end >= arena->size) return 0;
    arena->used = end;
    list->end = end;
    list->arena_used = arena->used;
    return arena->base + start;
}

/* Moves the items to a bigger block of the heap. */
static __inline__ s32 list_move(List *list, s32 extra) {
    s32 growth = list->growth;
    s32 capacity;
    Edge *items;
    s32 i;
    while (growth < extra) growth += list->growth;
    capacity = list->capacity + growth;
    items = (Edge *)av1_fn_0021d208(capacity * sizeof(Edge));
    if (!items) return 0;
    for (i = 0; i < list->capacity; i++) items[i] = ((Edge *)PS2_PTR(list->items))[i];
    if (list->items) av1_fn_0021d348(PS2_PTR(list->items));
    list->items = PS2_ADDR(items);
    list->capacity = capacity;
    return 1;
}

static __inline__ s32 list_extend(List *list, Arena *arena, s32 extra) {
    if (!arena_extend(list, arena, extra * sizeof(Edge))) return 0;
    list->capacity += extra;
    return 1;
}

static __inline__ s32 list_grow(List *list, s32 extra) {
    Arena *arena = (Arena *)PS2_PTR(list->arena);
    if (!arena) return (u8)list_move(list, extra);
    return (u8)list_extend(list, arena, extra);
}

/* Makes room for more items at the end; the first of them, or 0 when there is no memory. */
static __inline__ Edge *list_add(List *list, s32 count) {
    s32 missing = count + list->count - list->capacity;
    Edge *first;
    if (missing > 0 && !list_grow(list, missing)) return 0;
    first = (Edge *)PS2_PTR(list->items) + list->count;
    list->count += count;
    return first;
}

typedef struct {
    u8 pad_00[0x14];
    s32 edges;
} Mesh;

/* Index of the edge between two vertices of a mesh, which is added when it is new. -1: not an edge, or out of memory. */
s32 func_0024BC68(Mesh *mesh, s32 a, s32 b) {
    if (a >= 0 && b >= 0 && a != b) {
        List *list;
        Edge *edge;
        s32 low;
        s32 high;
        s32 count;
        s32 i;

        if (a < b) {
            low = a;
            high = b;
        } else {
            low = b;
            high = a;
        }
        list = (List *)PS2_PTR(mesh->edges);
        count = list->count;
        for (i = 0; i < count; i++) {
            const Edge *other = &((const Edge *)PS2_PTR(list->items))[i];
            if (low == other->low && high == other->high) return i;
        }
        edge = list_add((List *)PS2_PTR(mesh->edges), 1);
        if (edge) {
            edge->low = low;
            edge->high = high;
            return count;
        }
    }
    return -1;
}
