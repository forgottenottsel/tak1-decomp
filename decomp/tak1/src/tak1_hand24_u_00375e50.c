#include "ps2_vu0_mmi.h"

/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"

/* Reads a stream bit by bit. */
typedef struct {
    s64 bits;            /* 0x00 */
    s32 next;            /* 0x08: address of the next word */
    s32 start;           /* 0x0c */
    s32 bit_count;       /* 0x10 */
    s32 pad14;
    s64 position;        /* 0x18 */
    s32 buffer;          /* 0x20: address of the ring buffer */
    s32 buffer_end;      /* 0x24 */
    s32 buffer_size;     /* 0x28 */
} BitReader;

extern void av1_fn_00375ea8(void *reader, s32 count); /* fills up the bits */

/* Starts reading at an address in a ring buffer. */
void func_00375E50(BitReader *reader, s32 start, s32 buffer, s32 size) {
    reader->next = start;
    reader->bits = 0;
    reader->bit_count = 0;
    reader->position = 0;
    reader->start = start;
    reader->buffer = buffer;
    reader->buffer_end = buffer + size;
    reader->buffer_size = size;
    av1_fn_00375ea8(reader, 0);
}
