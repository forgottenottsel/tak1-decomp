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

/* Takes the block that a piece of memory was handed out from out of its list; 0 when it is not there. */
s32 func_0021E310(s32 *link, s32 memory) {
    s32 found;
    if (memory == 0) return 0;
    while (*link != 0) {
        if (BLOCK(*link)->alignment > NATURAL_ALIGNMENT) {
            s32 start = ALIGN_UP(BLOCK(*link)->start, BLOCK(*link)->alignment);
            if (memory == start) {
                found = *link;
                *link = BLOCK(*link)->next;
                return found;
            }
        } else {
            if (memory == BLOCK(*link)->start) {
                found = *link;
                *link = BLOCK(*link)->next;
                return found;
            }
        }
        link = &BLOCK(*link)->next;
    }
    return 0;
}
