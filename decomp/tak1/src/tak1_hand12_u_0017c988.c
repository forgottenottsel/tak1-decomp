#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 items; s32 count; } HandleList;

extern f32 av1_fn_0032a698(s32 handle);
extern void av1_fn_002bdf98(void *vm, void *context, s32 value);
extern void *av1_fn_002be098(void *vm, void *context);
extern u8 av1_g_00433b90[];
#define TIMERS ((HandleList *)(void *)av1_g_00433b90)

static __inline__ s32 *timer_slot(s32 i) { return &((s32 *)PS2_PTR(TIMERS->items))[i]; }

/* Script call: returns how many entries of the global list still have time left. */
void func_0017C988(void *vm, void *context) {
    s32 active = 0;
    s32 i;
    av1_fn_002be098(vm, context);
    for (i = 0; i < TIMERS->count; i++) {
        if (av1_fn_0032a698(*timer_slot(i)) > 0.0f) active++;
    }
    av1_fn_002bdf98(vm, context, active);
}
