#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d098(s32 memory);
extern void av1_fn_0021d2b8(void *memory);
extern void av1_fn_0021d348(void *memory);
extern void av1_fn_00245d18(void *self, u32 flags);
extern void av1_fn_0024b600(void *self, u32 flags);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);
extern u8 av1_g_0040eea0[];
extern u8 av1_g_0040eed0[];

#define NO_BLOCK 0xffffffffU

typedef struct {
    s16 delta;
    s16 pad;
    s32 fn;
} Method;

typedef struct {
    s32 data;      /* 0x00 */
    s32 count;     /* 0x04 */
    s32 capacity;  /* 0x08 */
    s32 grow;      /* 0x0c */
    u8 zero_fill;  /* 0x10 */
} PointerArray;

/* Fixed-size objects handed out from large blocks. */
typedef struct {
    s32 free;      /* 0x00 */
    s32 per_block; /* 0x04 */
    s32 blocks;    /* 0x08, PointerArray */
    s32 unused;    /* 0x0c */
} Pool;

typedef struct {
    s32 head;  /* 0x00 */
    s32 tail;  /* 0x04 */
    u8 owns;   /* 0x08, removed items are deleted */
    s32 count; /* 0x0c */
} List;

/* An object that lives in an arena; blocks are linked by their offset in the arena. */
typedef struct {
    s32 arena;    /* 0x00 */
    u32 previous; /* 0x04 */
    s32 next;     /* 0x08 */
    s32 end;      /* 0x0c */
    s32 vtable;   /* 0x10 */
} ArenaBlock;

/* Remembers a block and how full the arena was. */
typedef struct {
    s32 block; /* 0x00, ArenaBlock */
    s32 next;  /* 0x04, ArenaMark */
    s32 prev;  /* 0x08, ArenaMark */
    s32 used;  /* 0x0c */
    u32 last;  /* 0x10 */
} ArenaMark;

typedef struct {
    s32 memory;     /* 0x00 */
    u8 owns_memory; /* 0x04 */
    s32 capacity;   /* 0x08 */
    s32 used;       /* 0x0c */
    u32 last;       /* 0x10 */
    s32 size;       /* 0x14 */
    ArenaMark base; /* 0x18 */
    s32 top;        /* 0x2c, ArenaMark */
} Arena;

typedef struct { u8 pad_00[0x10]; s32 prev; s32 next; } Contact;
typedef struct { u8 pad_00[0x18]; s32 prev; s32 next; } Cell;
typedef struct { u8 pad_00[0x108]; s32 prev; s32 next; } Shape;
typedef struct { u8 pad_00[0x488]; s32 prev; s32 next; } Body;

typedef struct {
    s32 array; /* 0x00, PointerArray */
    s32 owns;  /* 0x04 */
} ItemList;

typedef struct {
    u8 pad_00[0x10];
    List cells;         /* 0x10 */
    u8 pad_20[0x10];
    Pool links;         /* 0x30 */
    Pool nodes;         /* 0x40 */
    ItemList items;     /* 0x50 */
    f32 scale;          /* 0x58 */
    PointerArray found; /* 0x5c */
} Grid;

typedef struct {
    u8 pad_00[0x30];
    s32 vtable;      /* 0x30 */
    s32 base_vtable; /* 0x34 */
} Ground;

typedef struct {
    s32 file;             /* 0x00 */
    Arena arena;          /* 0x04 */
    u8 pad_34[0x3c];
    List bodies;          /* 0x70 */
    u8 pad_80[0x1004];
    Ground ground;        /* 0x1084 */
    u8 pad_10bc[4];
    List shapes;          /* 0x10c0 */
    u8 pad_10d0[0x10];
    s32 grid;             /* 0x10e0 */
    List contacts;        /* 0x10e4 */
} World;

static __inline__ void delete_contact(Contact *contact) { av1_fn_0021d2b8(contact); }
static __inline__ void delete_cell(Cell *cell) { av1_fn_0021d2b8(cell); }

static __inline__ void delete_shape(Shape *shape) {
    if (shape != 0) {
        av1_fn_00245d18(shape, 3);
    }
}

static __inline__ void delete_body(Body *body) {
    if (body != 0) {
        av1_fn_0024b600(body, 3);
    }
}

static __inline__ s32 is_empty(const List *list) { return list->head == 0; }

static __inline__ s32 owns_items(const List *list) { return list->owns != 0; }

/* The original's list template: empties an owning list of Item, deleting every item. */
#define LIST_TEMPLATE(Item, name, delete_item)                    \
    static __inline__ void name(List *list) {                     \
        if (owns_items(list)) {                                   \
            while (!is_empty(list)) {                             \
                Item *item = (Item *)PS2_PTR(list->head);         \
                list->head = item->next;                          \
                if (list->tail == PS2_ADDR(item)) {               \
                    list->tail = item->prev;                      \
                } else {                                          \
                    ((Item *)PS2_PTR(item->next))->prev = item->prev; \
                }                                                 \
                if (owns_items(list)) {                           \
                    delete_item(item);                            \
                } else {                                          \
                    item->prev = 0;                               \
                    item->next = 0;                               \
                }                                                 \
                list->count--;                                    \
            }                                                     \
        }                                                         \
    }

LIST_TEMPLATE(Contact, clear_contacts, delete_contact)
LIST_TEMPLATE(Cell, clear_cells, delete_cell)
LIST_TEMPLATE(Shape, clear_shapes, delete_shape)
LIST_TEMPLATE(Body, clear_bodies, delete_body)

/* Slot of an element; a negative index means the last one. */
static __inline__ s32 *array_at(PointerArray *array, s32 index) {
    if (index >= 0) {
        if (index >= array->count) {
            return 0;
        }
    } else {
        index = array->count - 1;
    }
    return &((s32 *)PS2_PTR(array->data))[index];
}

static __inline__ void array_clear(PointerArray *array) {
    if (array->zero_fill && array->data != 0) {
        av1_fn_00380e38(PS2_PTR(array->data), 0, (u32)array->capacity * 4);
    }
    array->count = 0;
}

static __inline__ void array_delete(PointerArray *array) {
    if (array != 0) {
        if (array->data != 0) {
            av1_fn_0021d2b8(PS2_PTR(array->data));
        }
        av1_fn_0021d2b8(array);
    }
}

static __inline__ void pool_free(Pool *pool) {
    s32 count;
    s32 i;

    if (pool->blocks != 0) {
        count = ((PointerArray *)PS2_PTR(pool->blocks))->count;
        for (i = 0; i < count; i++) {
            s32 *block = &((s32 *)PS2_PTR(((PointerArray *)PS2_PTR(pool->blocks))->data))[i];
            if (*block != 0) {
                av1_fn_0021d348(PS2_PTR(*block));
            }
        }
        array_delete((PointerArray *)PS2_PTR(pool->blocks));
        pool->blocks = 0;
    }
}

static __inline__ void items_destroy(ItemList *items) {
    u32 count;
    u32 i;

    if (items->owns) {
        count = (u32)((PointerArray *)PS2_PTR(items->array))->count;
        for (i = 0; i < count; i++) {
            av1_fn_0021d2b8(PS2_PTR(*array_at((PointerArray *)PS2_PTR(items->array), (s32)i)));
        }
    }
    array_clear((PointerArray *)PS2_PTR(items->array));
    array_delete((PointerArray *)PS2_PTR(items->array));
}

static __inline__ void grid_delete(Grid *grid) {
    if (grid != 0) {
        if (grid->found.data != 0) {
            av1_fn_0021d2b8(PS2_PTR(grid->found.data));
        }
        items_destroy(&grid->items);
        pool_free(&grid->nodes);
        pool_free(&grid->links);
        clear_cells(&grid->cells);
        av1_fn_0021d2b8(grid);
    }
}

static __inline__ ArenaBlock *block_before(Arena *arena, ArenaBlock *block) {
    return (ArenaBlock *)PS2_PTR((u32)arena->memory + block->previous);
}

static __inline__ ArenaBlock *block_after(Arena *arena, ArenaBlock *block) {
    return (ArenaBlock *)PS2_PTR(arena->memory + block->next);
}

/* Takes a block out of the arena; space at the end can be used again. */
static __inline__ void arena_remove(Arena *arena, ArenaBlock *block) {
    if (block->end == arena->used) {
        arena->last = block->previous;
        if (arena->last == NO_BLOCK) {
            arena->used = 0;
        } else {
            ArenaBlock *last = (ArenaBlock *)PS2_PTR((u32)arena->memory + arena->last);
            arena->used = last->end;
            last->next = arena->used;
        }
    } else {
        block_after(arena, block)->previous = block->previous;
        if (block->previous != NO_BLOCK) {
            block_before(arena, block)->next = block->next;
        }
    }
}

/* Unlinks a mark and destroys the block it stands for. */
static __inline__ void mark_release(ArenaMark *mark) {
    if (mark->block != 0) {
        Arena *arena = (Arena *)PS2_PTR(((ArenaBlock *)PS2_PTR(mark->block))->arena);
        ArenaBlock *block;
        Method *destroy;

        if (PS2_ADDR(mark) == arena->top) {
            arena->top = mark->next;
        }
        ((ArenaMark *)PS2_PTR(mark->next))->prev = mark->prev;
        if (mark->prev != 0) {
            ((ArenaMark *)PS2_PTR(mark->prev))->next = mark->next;
        }
        block = (ArenaBlock *)PS2_PTR(mark->block);
        destroy = (Method *)PS2_PTR(block->vtable) + 1;
        PS2_CALLFN(void, (s32, s32), destroy->fn)(PS2_ADDR(block) + destroy->delta, 2);
        arena_remove(arena, (ArenaBlock *)PS2_PTR(mark->block));
        mark->block = 0;
        mark->next = 0;
        mark->prev = 0;
        mark->used = 0;
        mark->last = NO_BLOCK;
    }
}

static __inline__ void arena_reset(Arena *arena) {
    arena->memory = 0;
    arena->capacity = 0;
    arena->used = ((ArenaMark *)PS2_PTR(arena->top))->used;
    arena->last = ((ArenaMark *)PS2_PTR(arena->top))->last;
    arena->size = 0;
}

static __inline__ void arena_destroy(Arena *arena) {
    while (arena->base.prev != 0) {
        mark_release((ArenaMark *)PS2_PTR(arena->base.prev));
    }
    if (arena->memory != 0 && arena->owns_memory) {
        av1_fn_0021d098(arena->memory);
    }
    arena->size = 0;
    arena_reset(arena);
    mark_release(&arena->base);
}

static __inline__ void grid_clear(s32 *grid) {
    grid_delete((Grid *)PS2_PTR(*grid));
    *grid = 0;
}

static __inline__ void ground_destroy(Ground *ground) {
    ground->base_vtable = PS2_ADDR(av1_g_0040eea0);
    ground->vtable = PS2_ADDR(av1_g_0040eed0);
}

/* Destroys the collision world: its contacts, grid, shapes, bodies and arena. */
void func_002327A0(World *self, s32 flags) {
    clear_contacts(&self->contacts);
    grid_clear(&self->grid);
    ground_destroy(&self->ground);
    clear_shapes(&self->shapes);
    clear_bodies(&self->bodies);
    arena_destroy(&self->arena);
    if (flags & 1) {
        av1_fn_0021d2b8(self);
    }
}
