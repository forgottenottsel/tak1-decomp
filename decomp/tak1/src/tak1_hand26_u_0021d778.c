#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 next;        /* 0x00 */
    s32 start;       /* 0x04 */
    s32 free_list;   /* 0x08 */
    u8 pad0c[0x10];
    u32 tracks_lowest_free : 1; /* 0x1c */
    s32 number;      /* 0x20 */
    s32 name;        /* 0x24 */
    s32 pad28;
    s32 lowest_free; /* 0x2c */
} Heap;

typedef struct {
    u8 pad0[0xa];
    u16 tag;         /* 0xa */
} Block;

/* the function that picks a free block */
extern s32 av1_gp_00427e50;
extern const char av1_g_0040d938[];
extern const char av1_g_0040d950[];
extern void av1_fn_002174f0(const char *format, s32 name);
extern void av1_fn_0021a260(s32 code);
extern s32 av1_fn_0021dce8(s32 size, s32 alignment);
extern s32 av1_fn_0021e8a8(s32 free_list);
extern s32 av1_fn_0021e820(s32 block);

/* Hands out memory from a heap; returns 0 when there is no room. */
s32 func_0021D778(Heap *heap, s32 size, s32 alignment, u16 tag) {
    s32 full_size;
    s32 block;
    s32 free_size;
    if (heap->start == 0) {
        av1_fn_002174f0(av1_g_0040d938, heap->name);
        av1_fn_0021a260(0);
        PS2_EE_BREAK1();
    }
    if (heap->free_list == 0) {
        av1_fn_002174f0(av1_g_0040d950, heap->name);
        av1_fn_0021a260(0);
        return 0;
    }
    full_size = av1_fn_0021dce8(size, alignment);
    block = PS2_CALLFN(s32, (Heap *, s32, s32), av1_gp_00427e50)(heap, full_size, alignment);
    if (block == 0) {
        av1_fn_002174f0(av1_g_0040d950, heap->name);
        av1_fn_0021a260(0);
        return 0;
    }
    ((Block *)PS2_PTR(block))->tag = tag;
    if ((ps2_bool8)heap->tracks_lowest_free) {
        free_size = av1_fn_0021e8a8(heap->free_list);
        if (free_size < heap->lowest_free) heap->lowest_free = free_size;
    }
    return av1_fn_0021e820(block);
}
