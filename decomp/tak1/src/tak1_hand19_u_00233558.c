#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define NO_BLOCK 0xffffffffU

typedef struct { u8 pad000[0x488]; s32 previous; s32 next; } Mesh;
typedef struct { u8 pad000[0x108]; s32 previous; s32 next; } Water;
typedef struct { u8 pad00[0x18]; s32 previous; s32 next; } Node;
typedef struct { u8 pad00[0x10]; s32 previous; s32 next; } Actor;
/* Doubly linked list; the links sit at a different place in each kind of item. */
typedef struct { s32 first; s32 last; u8 owned; u8 pad09[3]; s32 count; } List;

/* A place in the arena that everything after it can be freed back to. */
typedef struct { s32 block; s32 previous; s32 next; u32 used; u32 last; } Mark;
typedef struct {
    s32 memory;
    u8 owned;               /* 0x04 */
    u8 pad05[3];
    s32 unk08;
    u32 used;               /* 0x0c */
    u32 last;               /* 0x10: newest block, ~0 = none */
    s32 size;               /* 0x14 */
    Mark first;             /* 0x18 */
    s32 current;            /* 0x2c: newest mark */
} Arena;
typedef struct { s32 arena; u32 previous; u32 next; u32 end; s32 vtable; } Block;
typedef struct { u8 pad00[8]; s16 delta; s16 pad0a; s32 destroy; } BlockVtable;

typedef struct { s32 items; s32 count; s32 capacity; s32 grow_by; u8 clear; } Array;
typedef struct { s32 array; s32 used; s32 unk08; s32 unk0c; } Chunks;
typedef struct { s32 unk00; s32 unk04; s32 array; s32 unk0c; } Objects;
typedef struct {
    u8 pad00[0x10];
    List nodes;             /* 0x10 */
    u8 pad20[0x10];
    Objects leaves;         /* 0x30 */
    Objects branches;       /* 0x40 */
    Chunks chunks;          /* 0x50; its last word is freed on its own */
} Tree;

typedef struct {
    s32 unk0000;
    Arena arena;            /* 0x0004 */
    u8 pad0034[0x3c];
    List meshes;            /* 0x0070 */
    u8 pad0080[0x1040];
    List waters;            /* 0x10c0 */
    u8 pad10d0[0x10];
    s32 tree;               /* 0x10e0 */
    List actors;            /* 0x10e4 */
} World;

extern void av1_fn_0021d098(s32 memory);
extern void av1_fn_0021d2b8(s32 memory);
extern void av1_fn_0021d348(s32 object);
extern void av1_fn_0024b600(s32 mesh, s32 how);
extern void av1_fn_00245d18(s32 water, s32 how);
extern void *av1_fn_00380e38(void *to, s32 value, u32 size);

/* Defines a function that takes every item out of a list, and deletes them if the list owns them. */
#define DEFINE_LIST_CLEAR(name, Type, delete_item) \
    static __inline__ void name(List *list) { \
        while (list->first) { \
            Type *item = (Type *)PS2_PTR(list->first); \
            list->first = item->next; \
            if (list->last == PS2_ADDR(item)) { \
                list->last = item->previous; \
            } else { \
                ((Type *)PS2_PTR(item->next))->previous = item->previous; \
            } \
            if (list->owned) { \
                delete_item(item); \
            } else { \
                item->previous = 0; \
                item->next = 0; \
            } \
            list->count--; \
        } \
    }
static __inline__ void mesh_delete(Mesh *mesh) { if (mesh) av1_fn_0024b600(PS2_ADDR(mesh), 3); }
static __inline__ void water_delete(Water *water) { if (water) av1_fn_00245d18(PS2_ADDR(water), 3); }
static __inline__ void node_delete(Node *node) { av1_fn_0021d2b8(PS2_ADDR(node)); }
static __inline__ void actor_delete(Actor *actor) { av1_fn_0021d2b8(PS2_ADDR(actor)); }
DEFINE_LIST_CLEAR(meshes_clear, Mesh, mesh_delete)
DEFINE_LIST_CLEAR(waters_clear, Water, water_delete)
DEFINE_LIST_CLEAR(nodes_clear, Node, node_delete)
DEFINE_LIST_CLEAR(actors_clear, Actor, actor_delete)
static __inline__ void nodes_destroy(List *list) { if (list->owned) nodes_clear(list); }

static __inline__ Array *array_of(s32 address) { return (Array *)PS2_PTR(address); }

/* The address of an entry: the last one for a negative index, 0 past the end. */
static __inline__ s32 array_entry(const Array *array, s32 i) {
    if (i < 0) {
        i = array->count - 1;
    } else if (i >= array->count) {
        return 0;
    }
    return array->items + i * 4;
}
static __inline__ void array_clear(Array *array) {
    if (array->clear) {
        if (array->items) av1_fn_00380e38(PS2_PTR(array->items), 0, array->capacity * 4);
    }
    array->count = 0;
}
static __inline__ void array_delete(s32 address) {
    if (address) {
        if (array_of(address)->items) av1_fn_0021d2b8(array_of(address)->items);
        av1_fn_0021d2b8(address);
    }
}

static __inline__ void chunks_free(Chunks *chunks) {
    if (chunks->used) {
        u32 count = array_of(chunks->array)->count;
        u32 i;
        for (i = 0; i < count; i++) {
            av1_fn_0021d2b8(*(const s32 *)PS2_PTR(array_entry(array_of(chunks->array), i)));
        }
    }
    array_clear(array_of(chunks->array));
    array_delete(chunks->array);
}

static __inline__ s32 *array_at(const Array *array, s32 i) { return &((s32 *)PS2_PTR(array->items))[i]; }

/* Deletes the objects of an array, then the array. */
static __inline__ void objects_free(Objects *objects) {
    if (objects->array) {
        s32 count = array_of(objects->array)->count;
        s32 i;
        for (i = 0; i < count; i++) {
            s32 object = *array_at(array_of(objects->array), i);
            if (object) av1_fn_0021d348(object);
        }
        array_delete(objects->array);
        objects->array = 0;
    }
}

static __inline__ void tree_delete(s32 address) {
    Tree *tree = (Tree *)PS2_PTR(address);

    if (address) {
        if (tree->chunks.unk0c) av1_fn_0021d2b8(tree->chunks.unk0c);
        chunks_free(&tree->chunks);
        objects_free(&tree->branches);
        objects_free(&tree->leaves);
        nodes_destroy(&tree->nodes);
        av1_fn_0021d2b8(address);
    }
}

static __inline__ void tree_reset(s32 *tree) {
    tree_delete(*tree);
    *tree = 0;
}

static __inline__ Block *arena_block(const Arena *arena, u32 offset) { return (Block *)PS2_PTR(arena->memory + offset); }
static __inline__ Block *next_block(const Arena *arena, const Block *block) { return (Block *)PS2_PTR(arena->memory + block->next); }
static __inline__ Mark *mark_at(s32 address) { return (Mark *)PS2_PTR(address); }

/* Gives a block back: the newest one shrinks the arena, any other is only taken out of the chain. */
static __inline__ void arena_release(Arena *arena, const Block *block) {
    if (block->end == arena->used) {
        u32 previous = block->previous;

        arena->last = previous;
        if (previous == NO_BLOCK) {
            arena->used = 0;
        } else {
            Block *newest = arena_block(arena, previous);

            arena->used = newest->end;
            newest->next = arena->used;
        }
    } else {
        next_block(arena, block)->previous = block->previous;
        if (block->previous != NO_BLOCK) {
            arena_block(arena, block->previous)->next = block->next;
        }
    }
}
static __inline__ void block_destroy(s32 block) {
    const BlockVtable *vtable = (const BlockVtable *)PS2_PTR(((const Block *)PS2_PTR(block))->vtable);
    PS2_CALLFN(void, (s32, s32), vtable->destroy)(block + vtable->delta, 2);
}
static __inline__ void mark_init(Mark *mark) {
    mark->block = 0;
    mark->previous = 0;
    mark->next = 0;
    mark->used = 0;
    mark->last = NO_BLOCK;
}
/* Frees a mark's block and takes the mark out of the chain. */
static __inline__ void mark_free(Mark *mark) {
    if (mark->block) {
        Arena *arena = (Arena *)PS2_PTR(((const Block *)PS2_PTR(mark->block))->arena);

        if (PS2_ADDR(mark) == arena->current) arena->current = mark->previous;
        mark_at(mark->previous)->next = mark->next;
        if (mark->next) mark_at(mark->next)->previous = mark->previous;
        block_destroy(mark->block);
        arena_release(arena, (const Block *)PS2_PTR(mark->block));
        mark_init(mark);
    }
}
static __inline__ void arena_rewind(Arena *arena) {
    arena->unk08 = 0;
    arena->used = mark_at(arena->current)->used;
    arena->last = mark_at(arena->current)->last;
    arena->size = 0;
}
static __inline__ void arena_close(Arena *arena) {
    while (arena->first.next) {
        mark_free(mark_at(arena->first.next));
    }
    if (arena->memory && arena->owned) av1_fn_0021d098(arena->memory);
    arena->size = 0;
    arena->memory = 0;
    arena_rewind(arena);
}

/* Empties the collision world. */
void func_00233558(World *self) {
    meshes_clear(&self->meshes);
    waters_clear(&self->waters);
    tree_reset(&self->tree);
    arena_close(&self->arena);
    actors_clear(&self->actors);
}
