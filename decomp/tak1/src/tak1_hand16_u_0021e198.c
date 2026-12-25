#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A piece of heap memory. What is handed out starts at the first multiple of the alignment. */
typedef struct {
    s32 next;       /* 0x0 */
    s32 start;      /* 0x4 */
    u16 alignment;  /* 0x8 */
} Block;

enum { NATURAL_ALIGNMENT = 16 };

#define BLOCK(address) ((Block *)PS2_PTR(address))
#define ALIGN_UP(value, alignment) (((value) + ((alignment) - 1)) & ~((alignment) - 1))

/* Finds the block that a piece of memory was handed out from; 0 when it is not in the list. */
s32 func_0021E198(s32 block, s32 memory) {
    while (block != 0) {
        if (BLOCK(block)->alignment > NATURAL_ALIGNMENT) {
            s32 start = ALIGN_UP(BLOCK(block)->start, BLOCK(block)->alignment);
            if (memory == start) return block;
        } else {
            if (memory == BLOCK(block)->start) return block;
        }
        block = BLOCK(block)->next;
    }
    return 0;
}
