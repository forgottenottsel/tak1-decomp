#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d2b8(s32 memory);
extern void av1_fn_002a21b0(s32 owner);
extern void av1_fn_002a2b00(s32 owner);
extern void av1_fn_002a2c40(s32 owner);
extern u8 av1_g_00440d10[];

typedef struct {
    s32 data;
    s32 count;
    s32 capacity;
} Array;

typedef struct {
    u8 pad_000[0x114];
    s32 owners[3];          /* 0x114 */
    u8 pad_120[0xc];
    s32 busy;               /* 0x12c */
    u8 paused;              /* 0x130 */
    u16 limit;              /* 0x132 */
    u8 enabled;             /* 0x134 */
    u8 shown;               /* 0x135 */
    u8 hidden;              /* 0x136 */
    s32 lists[5];           /* 0x138: arrays */
    s32 used[5];            /* 0x14c */
    u8 pad_160[0x1c];
    s32 drawn[5];           /* 0x17c */
    s32 total;              /* 0x190 */
} EffectPools;

#define POOLS ((EffectPools *)(void *)av1_g_00440d10)

static __inline__ void array_clear(Array *array) {
    if (array->data != 0) av1_fn_0021d2b8(array->data);
    array->count = 0;
    array->capacity = 0;
    array->data = 0;
}

/* Stops all effects and puts the effect system back to its starting state. */
void func_002A1A80(void) {
    s32 i;
    av1_fn_002a2b00(0);
    av1_fn_002a2c40(0);
    POOLS->enabled = 1;
    POOLS->busy = 0;
    POOLS->shown = 0;
    POOLS->hidden = 0;
    for (i = 0; i < 3; i++) {
        if (POOLS->owners[i] != 0) av1_fn_002a21b0(POOLS->owners[i]);
    }
    POOLS->limit = 0x9000;
    POOLS->paused = 0;
    array_clear((Array *)PS2_PTR(POOLS->lists[0]));
    array_clear((Array *)PS2_PTR(POOLS->lists[1]));
    array_clear((Array *)PS2_PTR(POOLS->lists[2]));
    array_clear((Array *)PS2_PTR(POOLS->lists[3]));
    array_clear((Array *)PS2_PTR(POOLS->lists[4]));
    POOLS->used[0] = 0;
    POOLS->used[1] = 0;
    POOLS->used[2] = 0;
    POOLS->used[3] = 0;
    POOLS->used[4] = 0;
    POOLS->drawn[0] = 0;
    POOLS->drawn[1] = 0;
    POOLS->drawn[2] = 0;
    POOLS->drawn[3] = 0;
    POOLS->drawn[4] = 0;
    POOLS->total = 0;
}
