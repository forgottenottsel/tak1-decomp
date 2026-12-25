#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 script, s32 ctx);
extern void av1_fn_0028e3a0(s32 item);
extern u8 av1_g_0043f9a0[];

typedef struct {
    u8 pad_00[0x1c];
    f32 step;
} Clock;

typedef struct {
    u8 pad_00[0x8c];
    f32 fade;
} Item;

#define CLOCK ((const Clock *)(const void *)av1_g_0043f9a0)

/* Moves a value towards a target by one step. */
static __inline__ void approach(f32 *value, f32 target, f32 step) {
    if (target < *value) {
        *value -= step;
        if (*value < target) *value = target;
    } else if (*value < target) {
        *value += step;
        if (target < *value) *value = target;
    }
}

/* Script function: fades a list of items in, or out; items that are fully out are released. */
void func_0016FB40(s32 script, s32 ctx) {
    s32 is_in = av1_fn_002be098(script, ctx);
    s32 count = av1_fn_002be098(script, ctx);
    s32 list = av1_fn_002be098(script, ctx);
    s32 i;

    if (list == 0) return;
    for (i = 0; i < count; i++) {
        s32 *items = (s32 *)PS2_PTR(list);
        if (items[i] == 0) continue;
        if (is_in) {
            approach(&((Item *)PS2_PTR(items[i]))->fade, 1.0f, CLOCK->step);
        } else {
            approach(&((Item *)PS2_PTR(items[i]))->fade, 0.0f, CLOCK->step);
            if (((Item *)PS2_PTR(items[i]))->fade == 0.0f) av1_fn_0028e3a0(items[i]);
        }
    }
}
