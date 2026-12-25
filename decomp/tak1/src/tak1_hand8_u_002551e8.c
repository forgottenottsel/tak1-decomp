#include "ps2_types.h"

typedef struct { u32 mask; u32 last_bit; u8 pad8[8]; u32 width; u32 rows; u8 pad18[8]; u32 stride; } Block;

extern u32 av1_g_0045ed90[];

/* Finds a free place for a block in the page bitmap, marks it used and returns its bit number, or -1. */
u32 func_002551E8(Block *block) {
    u32 total = block->stride * block->rows;
    u32 word;
    u32 bit;
    u32 mask;
    u32 i;

    for (word = 0; word <= 0x201 - total; word++) {
        mask = block->mask;
        for (bit = 0; bit <= block->last_bit; bit++) {
            if ((av1_g_0045ed90[word] & mask) == 0) {
                for (i = 0; i < total; i++) {
                    if (i % block->stride < block->width && (av1_g_0045ed90[word + i] & mask) != 0) break;
                }
                if (i == total) {
                    for (i = 0; i < total; i++) {
                        if (i % block->stride < block->width) av1_g_0045ed90[word + i] |= mask;
                    }
                    return word * 32 + bit;
                }
            }
            mask <<= 1;
        }
    }
    return 0xffffffffU;
}
