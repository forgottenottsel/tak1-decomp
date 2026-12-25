#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0021d208(s32 bytes);
extern void av1_fn_0021d348(void *block);

typedef struct {
    ps2_u128 position;
    ps2_u128 normal;
} Vertex;

/* Squared distance between two points. */
static __inline__ f32 dist2(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one;
    ps2_u128 acc;
    ps2_u128 d;
    f32 f;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(d, one, acc, d);
    PS2_VU0J_QMFC2(f, d);
    return f;
}

/* A new vertex is left as it is. */
static __inline__ void vertex_construct(Vertex *vertex) { (void)vertex; }

static __inline__ Vertex *vertices_new(s32 count) {
    Vertex *vertices = (Vertex *)av1_fn_0021d208(count * sizeof(Vertex));
    s32 i;
    for (i = count - 1; i != -1; i--) vertex_construct(&vertices[i]);
    return vertices;
}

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
    Vertex *items;
    s32 i;
    while (growth < extra) growth += list->growth;
    capacity = list->capacity + growth;
    items = vertices_new(capacity);
    if (!items) return 0;
    for (i = 0; i < list->capacity; i++) items[i] = ((Vertex *)PS2_PTR(list->items))[i];
    if (list->items) av1_fn_0021d348(PS2_PTR(list->items));
    list->items = PS2_ADDR(items);
    list->capacity = capacity;
    return 1;
}

static __inline__ s32 list_extend(List *list, Arena *arena, s32 extra) {
    if (!arena_extend(list, arena, extra * sizeof(Vertex))) return 0;
    list->capacity += extra;
    return 1;
}

static __inline__ s32 list_grow(List *list, s32 extra) {
    Arena *arena = (Arena *)PS2_PTR(list->arena);
    if (!arena) return (u8)list_move(list, extra);
    return (u8)list_extend(list, arena, extra);
}

/* Makes room for more items at the end; the first of them, or 0 when there is no memory. */
static __inline__ Vertex *list_add(List *list, s32 count) {
    s32 missing = count + list->count - list->capacity;
    Vertex *first;
    if (missing > 0 && !list_grow(list, missing)) return 0;
    first = (Vertex *)PS2_PTR(list->items) + list->count;
    list->count += count;
    return first;
}

typedef struct {
    u8 pad_00[0x10];
    s32 vertices;
} Mesh;

/* Index of the vertex of a mesh at a position, which is added when there is none. -1: out of memory. */
s32 func_0024B938(Mesh *mesh, ps2_u128 position, ps2_u128 normal) {
    List *list = (List *)PS2_PTR(mesh->vertices);
    s32 count = list->count;
    Vertex *vertex;
    ps2_u128 here;
    s32 i;

    for (i = 0; i < count; i++) {
        PS2_VU0J_QMTC2(here, position);
        if (dist2(here, ((const Vertex *)PS2_PTR(list->items))[i].position) < 0.0001f) return i;
    }
    vertex = list_add((List *)PS2_PTR(mesh->vertices), 1);
    if (!vertex) return -1;
    vertex->position = position;
    vertex->normal = normal;
    return count;
}
