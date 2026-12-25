#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00331600(s32 n);

typedef struct Bag {
    u8 pad[4];
    s32 mode;
    s32 count;
    u32 state;
    s32 items; /* s32 * */
} Bag;

s32 func_0034C868(s32 a0, Bag *bag) {
    s32 avail[32];
    s32 ret = 0;
    (void)a0;

    switch (bag->mode) {
        case 1:
            ret = ((s32 *)PS2_PTR(bag->items))[av1_fn_00331600(bag->count)];
            break;
        case 2: {
            s32 n = 0;
            s32 i;
            s32 idx;
            for (i = 0; i < bag->count; i++) {
                if ((bag->state & (1U << i)) == 0) {
                    avail[n++] = i;
                }
            }
            if (n == 0) {
                bag->state = 0;
                idx = av1_fn_00331600(bag->count);
            } else {
                idx = avail[av1_fn_00331600(n)];
            }
            bag->state |= (1U << idx);
            ret = ((s32 *)PS2_PTR(bag->items))[idx];
            break;
        }
        case 3: {
            s32 idx;
            if (av1_fn_00331600(100) < 20) {
                idx = av1_fn_00331600(bag->count);
            } else {
                idx = (s32)((bag->state + 1U) % (u32)bag->count);
            }
            bag->state = (u32)idx;
            ret = ((s32 *)PS2_PTR(bag->items))[idx];
            break;
        }
    }
    return ret;
}
