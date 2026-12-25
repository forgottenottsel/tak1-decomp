#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 start; ps2_u128 end; } Edge;
typedef struct { s32 memory; u8 pad04[8]; u32 used; u32 last; u32 size; } Arena;
/* Growing array of edges, kept in an arena or on the heap. */
typedef struct {
    s32 arena;        /* 0x00: 0 when it is on the heap */
    u32 previous;
    u32 next;
    u32 end;
    u8 pad10[0x10];
    s32 grow_by;      /* 0x20 */
    s32 count;        /* 0x24 */
    s32 capacity;     /* 0x28 */
    s32 items;        /* 0x2c */
} EdgeList;
typedef struct { s32 arena; s32 list; } EdgeSet;

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d348(s32 memory);
extern void av1_fn_002855b0(ps2_u128 start, ps2_u128 end, s32 kind);

static __inline__ f32 vec_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }

static __inline__ s32 same_point(const ps2_u128 *a, const ps2_u128 *b) {
    s32 same = 0;
    if (vec_x(*a) == vec_x(*b) && vec_y(*a) == vec_y(*b) && vec_z(*a) == vec_z(*b)) same = 1;
    return same;
}

#define LIST(set) ((EdgeList *)PS2_PTR((set)->list))
#define EDGES(list) ((Edge *)PS2_PTR((list)->items))

static __inline__ const Edge *set_edge(const EdgeSet *set, s32 index) { return &EDGES(LIST(set))[index]; }
/* Whether the list already has this edge at the index, in either direction. */
static __inline__ s32 is_edge(const EdgeSet *set, s32 index, ps2_u128 start, ps2_u128 end) {
    s32 same = 0;
    if ((same_point(&start, &set_edge(set, index)->start) && same_point(&end, &set_edge(set, index)->end)) ||
        (same_point(&end, &set_edge(set, index)->start) && same_point(&start, &set_edge(set, index)->end))) same = 1;
    return same;
}

/* Takes size bytes, rounded up to 16, from the arena; returns their address, or 0 when it is full. */
static __inline__ s32 arena_alloc(Arena *arena, s32 size, EdgeList *owner) {
    s32 odd = size & 0xf;
    u32 start;
    u32 end;
    if (odd != 0) size += 0x10 - odd;
    start = arena->used;
    end = start + size;
    if (end >= arena->size) return 0;
    arena->used = end;
    owner->next = end;
    owner->end = arena->used;
    return arena->memory + start;
}
static __inline__ s32 list_grow_arena(EdgeList *list, s32 extra) {
    if (arena_alloc((Arena *)PS2_PTR(list->arena), extra * (s32)sizeof(Edge), list) == 0) return 0;
    list->capacity += extra;
    return 1;
}
static __inline__ Edge *edges_new(s32 count) {
    Edge *edges = (Edge *)PS2_PTR(av1_fn_0021d208(count * (s32)sizeof(Edge)));
    s32 i;
    for (i = count - 1; i != -1; i--) {
    }
    return edges;
}
static __inline__ s32 list_grow_heap(EdgeList *list, s32 extra) {
    s32 grow = list->grow_by;
    s32 capacity;
    Edge *edges;
    s32 i;

    while (grow < extra) grow += list->grow_by;
    capacity = list->capacity + grow;
    edges = edges_new(capacity);
    if (edges == 0) return 0;
    for (i = 0; i < list->capacity; i++) edges[i] = EDGES(list)[i];
    if (list->items != 0) av1_fn_0021d348(list->items);
    list->items = PS2_ADDR(edges);
    list->capacity = capacity;
    return 1;
}
static __inline__ s32 list_reserve(EdgeList *list, s32 extra) {
    if (list->arena == 0) return (u8)list_grow_heap(list, extra);
    return (u8)list_grow_arena(list, extra);
}
/* Makes room for one more edge at the end; returns 0 when there is no memory. */
static __inline__ Edge *list_add(EdgeList *list) {
    s32 needed = list->count + 1;
    s32 last;
    s32 missing = needed - list->capacity;
    if (missing > 0 && !list_reserve(list, missing)) return 0;
    last = list->count;
    list->count = last + 1;
    return &EDGES(list)[last];
}

static __inline__ void edge_set(Edge *edge, ps2_u128 start, ps2_u128 end) {
    edge->start = start;
    edge->end = end;
}

/* Adds an edge to the set unless it is already there; returns 0 when there is no memory. */
s32 func_002490e8(void *self, ps2_u128 start, ps2_u128 end, EdgeSet *set) {
    Edge *edge;
    s32 i;

    (void)self;
    for (i = 0; i < LIST(set)->count; i++) {
        u8 found = is_edge(set, i, start, end);
        if (found) return 1;
    }
    edge = list_add(LIST(set));
    if (edge == 0) return 0;
    edge_set(edge, start, end);
    av1_fn_002855b0(start, end, 1);
    return 1;
}
