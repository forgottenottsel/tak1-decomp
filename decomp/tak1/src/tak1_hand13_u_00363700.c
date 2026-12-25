#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A block of memory that is shared by small pieces. */
typedef struct Block {
    s32 size;
    s32 pad4;
    s32 pieces;             /* 0x08: in use */
    s32 next;     /* 0x0c */
    s32 previous; /* 0x10 */
} Block;

extern void *av1_gp_0042bfac; /* the first block */
extern s32 av1_gp_0042bfb8;   /* pieces with memory of their own */
extern s32 av1_g_0042cfdc;   /* pieces in blocks */
extern s32 av1_g_0042cfe0;   /* blocks */
extern void av1_fn_0021d2b8(void *memory); /* gives it back */

/* Gives back a piece of memory, and its block with the last one. */
void func_00363700(u8 *piece) {
    Block *block;

    if (!piece) return;
    for (block = av1_gp_0042bfac; block; block = (struct Block *)PS2_PTR(block->next)) {
        if ((u8 *)block < piece && piece < (u8 *)block + block->size) {
            block->pieces--;
            av1_g_0042cfdc--;
            if (block->pieces == 0) {
                if (block->previous) ((struct Block *)PS2_PTR(block->previous))->next = block->next;
                else av1_gp_0042bfac = (struct Block *)PS2_PTR(block->next);
                if (block->next) ((struct Block *)PS2_PTR(block->next))->previous = block->previous;
                av1_g_0042cfe0--;
                av1_fn_0021d2b8(block);
            }
            return;
        }
    }
    av1_gp_0042bfb8--;
    av1_fn_0021d2b8(piece);
}
