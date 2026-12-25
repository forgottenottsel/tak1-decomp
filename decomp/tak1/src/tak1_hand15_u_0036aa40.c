#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern volatile s32 av1_g_003e7bd4;
extern void av1_fn_0036a990(volatile s32 *state);

#define UNCACHED 0x20000000

/* The unaligned ends of a read, which the I/O processor sends apart from the rest. */
typedef struct {
    s32 head_size;
    s32 tail_size;
    s32 head_to;
    s32 tail_to;
    u8 head[64];
    u8 tail[64];
} ReadEnds;

/* A read has finished: copies its unaligned ends to where they belong. */
void func_0036AA40(s32 address) {
    const ReadEnds *ends = (const ReadEnds *)PS2_PTR(address | UNCACHED);
    u8 *to;
    s32 i;

    if (ends->head_size > 0) {
        to = (u8 *)PS2_PTR(ends->head_to);
        for (i = 0; i < ends->head_size; i++) to[i] = ends->head[i];
    }
    if (ends->tail_size > 0) {
        to = (u8 *)PS2_PTR(ends->tail_to);
        for (i = 0; i < ends->tail_size; i++) to[i] = ends->tail[i];
    }
    av1_fn_0036a990(&av1_g_003e7bd4);
}
