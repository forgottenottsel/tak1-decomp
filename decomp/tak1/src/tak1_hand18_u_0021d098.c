#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042cb2c[]; /* heaps in use */
extern u8 av1_gp_00427e60[8];
extern s32 av1_fn_0021e0e8(s32 heaps, u32 memory);
extern void av1_fn_002d8620(const void *message);
extern s32 av1_fn_0021e310(s32 *list, u32 memory);
extern void av1_fn_0021e540(s32 heap, s32 block);

typedef struct {
    s32 pad0[3];
    s32 used_list; /* 0xc */
} Heap;

/* Gives a piece of memory back to the heap it came from; returns 0 when that heap does not know it. */
s32 func_0021D098(u32 memory) {
    s32 heap = av1_fn_0021e0e8(av1_g_0042cb2c[0], memory);
    s32 block;
    if (heap == 0) {
        av1_fn_002d8620(av1_gp_00427e60);
        PS2_EE_BREAK1();
    }
    block = av1_fn_0021e310(&((Heap *)PS2_PTR(heap))->used_list, memory);
    if (block == 0) return 0;
    av1_fn_0021e540(heap, block);
    return 1;
}
