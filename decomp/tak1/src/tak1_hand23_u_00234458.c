#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
/* Arguments after the named one: on the PS2 each takes 8 bytes. */
#if defined(__mips__)
typedef s32 *ArgumentList;
#define ARGUMENTS_AFTER(list, last) \
    ((list) = (s32 *)((__builtin_args_info(0) < 8) ? ((u8 *)__builtin_next_arg(last) - (8 - __builtin_args_info(0)) * 8) \
                                                   : (u8 *)__builtin_next_arg(last)))
#define NEXT_ARGUMENT(list) ((list) += 2, (list)[-2])
#define ARGUMENTS_END(list) ((void)0)
#else
#include <stdarg.h>
typedef va_list ArgumentList;
#define ARGUMENTS_AFTER(list, last) va_start(list, last)
#define NEXT_ARGUMENT(list) va_arg(list, s32)
#define ARGUMENTS_END(list) va_end(list)
#endif

#define NO_BLOCK 0xffffffffU

typedef struct {
    s32 memory;    /* 0x00 */
    u8 pad04[8];
    s32 used;      /* 0x0c */
    u32 last;      /* 0x10: newest block */
    u32 size;      /* 0x14 */
} Arena;
typedef struct { s16 delta; s16 pad02; s32 fn; } Method;
/* Blocks are linked by their offset in the arena. */
typedef struct {
    s32 arena;     /* 0x00: 0 = made with new */
    u32 previous;  /* 0x04 */
    s32 next;      /* 0x08 */
    s32 end;       /* 0x0c */
    s32 methods;   /* 0x10 */
} Block;
/* A growing array of addresses, in the arena or on the heap. */
typedef struct {
    Block block;
    u8 pad14[0xc];
    s32 grow_by;   /* 0x20 */
    s32 count;     /* 0x24 */
    s32 capacity;  /* 0x28 */
    s32 items;     /* 0x2c */
} Array;

/* the arena in use, 0 = none */
extern s32 av1_g_00428724;
/* methods of Array */
extern u8 av1_g_0040ee20[];
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d348(s32 memory);

static __inline__ Block *arena_block(const Arena *arena, u32 at) { return (Block *)PS2_PTR(arena->memory + at); }

static __inline__ Block *block_after(const Arena *arena, const Block *block) { return (Block *)PS2_PTR(arena->memory + block->next); }
static __inline__ void *arena_new(Arena *arena, s32 size) {
    Block *block;
    if ((u32)(arena->used + size) >= arena->size) return 0;
    block = (Block *)PS2_PTR(arena->memory + arena->used);
    block->previous = arena->last;
    arena->last = arena->used;
    arena->used += size;
    block->next = arena->used;
    block->end = arena->used;
    return block;
}
/* Takes a block out of the arena; space at the end can be used again. */
static __inline__ void arena_remove(Arena *arena, Block *block) {
    if (block->end == arena->used) {
        arena->last = block->previous;
        if (arena->last == NO_BLOCK) {
            arena->used = 0;
        } else {
            Block *last = arena_block(arena, arena->last);
            arena->used = last->end;
            last->next = arena->used;
        }
    } else {
        block_after(arena, block)->previous = block->previous;
        if (block->previous != NO_BLOCK) arena_block(arena, block->previous)->next = block->next;
    }
}

static __inline__ Array *array_new_in(Arena *arena) {
    Array *array = (Array *)arena_new(arena, sizeof(Array));
    if (array != 0) {
        array->block.arena = PS2_ADDR(arena);
        array->capacity = 0;
        array->block.methods = PS2_ADDR(av1_g_0040ee20);
        array->count = 0;
        array->items = arena->memory + arena->used;
    }
    return array;
}
static __inline__ Array *array_new(void) {
    Array *array = (Array *)PS2_PTR(av1_fn_0021d158(sizeof(Array)));
    array->grow_by = 5;
    array->block.methods = PS2_ADDR(av1_g_0040ee20);
    array->block.arena = 0;
    array->capacity = 0;
    array->count = 0;
    array->items = 0;
    return array;
}
#define METHODS(array) ((const Method *)PS2_PTR((array)->block.methods))
static __inline__ void array_destroy(Array *array, s32 how) {
    PS2_CALLFN(void, (s32, s32), METHODS(array)[1].fn)(PS2_ADDR(array) + METHODS(array)[1].delta, how);
}
static __inline__ void array_delete(Array *array) {
    if (array != 0) {
        if (array->block.arena != 0) {
            array_destroy(array, 2);
            arena_remove((Arena *)PS2_PTR(array->block.arena), &array->block);
        } else {
            array_destroy(array, 3);
        }
    }
}

static __inline__ s32 *array_items(const Array *array) { return (s32 *)PS2_PTR(array->items); }

static __inline__ ps2_bool8 heap_grow(Array *array, s32 need) {
    s32 grow_by = array->grow_by, step = grow_by, capacity, items, i;
    while (step < need) step += grow_by;
    capacity = array->capacity + step;
    items = av1_fn_0021d208(capacity * 4);
    if (items == 0) return 0;
    for (i = 0; i < array->capacity; i++) ((s32 *)PS2_PTR(items))[i] = array_items(array)[i];
    if (array->items != 0) av1_fn_0021d348(array->items);
    array->items = items;
    array->capacity = capacity;
    return 1;
}
/* Makes the last block larger, by a multiple of 16 bytes; returns where the new part starts. */
static __inline__ s32 arena_extend(Arena *arena, Block *block, s32 size) {
    s32 over = size & 15, start, end;
    if (over != 0) {
        s32 aligned = size + 16;
        size = aligned - over;
    }
    start = arena->used;
    end = start + size;
    if ((u32)end >= arena->size) return 0;
    arena->used = end;
    block->next = end;
    block->end = arena->used;
    return arena->memory + start;
}
static __inline__ ps2_bool8 arena_grow(Array *array, s32 need) {
    if (arena_extend((Arena *)PS2_PTR(array->block.arena), &array->block, need * 4) == 0) return 0;
    array->capacity += need;
    return 1;
}
static __inline__ s32 array_grow(Array *array, s32 need) {
    ps2_bool8 done;
    if (array->block.arena == 0) done = heap_grow(array, need);
    else done = arena_grow(array, need);
    return done;
}
/* Makes room for one more item and returns its place, 0 when memory has run out. */
static __inline__ s32 *array_add(Array *array) {
    s32 wanted = array->count + 1, more = wanted - array->capacity, i;
    if (more > 0 && !array_grow(array, more)) return 0;
    i = array->count;
    array->count = i + 1;
    return &array_items(array)[i];
}

/* Makes an array of the given addresses; the list ends with a 0. Returns 0 when it would be empty. */
s32 func_00234458(s32 item, ...) {
    Arena *arena = (Arena *)PS2_PTR(av1_g_00428724);
    Array *array;
    ArgumentList rest;
    s32 address;

    if (arena != 0) array = array_new_in(arena);
    else array = array_new();
    if (array == 0) return 0;
    array->count = 0;
    ARGUMENTS_AFTER(rest, item);
    for (address = item; address != 0; address = NEXT_ARGUMENT(rest)) {
        s32 *place = array_add(array);
        if (place == 0) break;
        *place = address;
    }
    ARGUMENTS_END(rest);
    if (array->count <= 0) {
        array_delete(array);
        return 0;
    }
    return PS2_ADDR(array);
}
