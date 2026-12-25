#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

typedef struct {
    u8 pad00[0x38];
    s32 memory;     /* 0x38 */
    s32 used;       /* 0x3c, in words */
    s32 start[4];   /* 0x40 */
    s32 size[4];    /* 0x50, in words */
} Pools;

extern u8 av1_g_00440f30[];

#define POOLS ((Pools *)av1_g_00440f30)

/* Lays the four pools out one after the other in their shared memory. */
void func_002ADC60(void) {
    s32 i;
    POOLS->used = 0;
    for (i = 0; i < 4; i++) {
        POOLS->start[i] = POOLS->memory + POOLS->used * 4;
        POOLS->used += POOLS->size[i];
    }
}
