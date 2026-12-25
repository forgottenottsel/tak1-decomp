#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 next;       /* 0x00 */
    u32 start;      /* 0x04 */
    s32 free_list;  /* 0x08 */
    s32 used_list;  /* 0x0c */
    s32 named_list; /* 0x10 */
    u32 memory;     /* 0x14 */
    u32 size;       /* 0x18 */
    s32 flags;      /* 0x1c */
    s32 number;     /* 0x20 */
    s32 name;       /* 0x24 */
    u16 tag;        /* 0x28 */
    u8 pad2a[6];
    s32 blocks;     /* 0x30 */
} Heap;

enum { BLOCK_BYTES = 16, ALIGNMENT = 16 };

extern s32 av1_g_0042cb28[]; /* heaps that are free */
extern s32 av1_g_0042cb2c[]; /* heaps in use */
extern u8 av1_g_0040d920[];
extern void av1_fn_002d8620(const void *message);
extern void av1_fn_0021d630(u32 blocks, s32 count);
extern s32 av1_fn_0021d6e0(void *heap, u32 memory, u32 size, s32 alignment);
extern void av1_fn_0021eb40(s32 number, s32 value);

/* Makes a heap in a piece of memory, which starts with the table of its blocks; returns its number. */
s32 func_0021CB00(u32 start, u32 size, s32 flags, s32 name, s32 blocks, u16 tag) {
    u32 table_end;
    Heap *heap;
    if (av1_g_0042cb28[0] == 0) {
        av1_fn_002d8620(av1_g_0040d920);
        PS2_EE_BREAK1();
    }
    heap = (Heap *)PS2_PTR(av1_g_0042cb28[0]);
    av1_g_0042cb28[0] = heap->next;
    heap->next = av1_g_0042cb2c[0];
    av1_g_0042cb2c[0] = PS2_ADDR(heap);
    heap->flags = flags;
    heap->tag = tag;
    heap->name = name;
    heap->used_list = 0;
    heap->named_list = 0;
    heap->blocks = blocks;
    heap->start = start;
    av1_fn_0021d630(heap->start, blocks);
    table_end = start + blocks * BLOCK_BYTES;
    heap->memory = (table_end + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1);
    size = size - blocks * BLOCK_BYTES;
    size = size - (heap->memory - table_end);
    size = size & ~(ALIGNMENT - 1);
    heap->size = size;
    heap->free_list = av1_fn_0021d6e0(heap, heap->memory, size, ALIGNMENT);
    av1_fn_0021eb40(heap->number, 0);
    return heap->number;
}
