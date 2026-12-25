#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* DMA tag */
typedef struct {
    u32 size : 16;
    u32 pad : 12;
    u32 id : 3;
    u32 interrupt : 1;
} TagBits;
typedef struct { union { u32 raw; TagBits bits; } head; s32 target; u32 pad[2]; } DmaTag;

enum { TAG_REF = 3, TAG_CALL = 5, TAG_RET = 6 };

extern void av1_fn_0037c738(void *tag, u32 address); /* sets the tag's address */

static __inline__ void set_tag(DmaTag *tag, u32 id, u32 size, u32 address) {
    tag->head.bits.size = size;
    tag->head.bits.id = id;
    av1_fn_0037c738(tag, address);
}

/* Turns a list of symbolic entries into DMA tags in place: -1 calls a list placed relative to this one, -2 is a return, -3 the final
 * return, and any other number refers to that block of the data. */
void func_0037BB60(void *self, DmaTag *tag, u32 address, u32 data, u32 block_size) {
    (void)self;
    for (;; tag++, address += 0x10) {
        s32 target = tag->target;
        if (target == -1) {
            u32 offset = tag->head.raw;
            set_tag(tag, TAG_CALL, 0, address + offset);
        } else if (target == -2) {
            tag->head.raw = 0;
            tag->target = 0;
            set_tag(tag, TAG_RET, 0, 0);
        } else if (target == -3) {
            tag->head.raw = 0;
            tag->target = 0;
            set_tag(tag, TAG_RET, 0, 0);
            return;
        } else {
            set_tag(tag, TAG_REF, block_size, data + ((target * block_size) << 4));
        }
    }
}
