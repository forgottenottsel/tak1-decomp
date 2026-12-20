#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *av1_g_00440f64;
extern void av1_fn_0013d4c8(void *a0, s32 a1);

struct O_0013D450 {
    u8 pad[0x240];
    s32 ids[2];
    s32 n;
};

s32 func_0013D450(struct O_0013D450 *o) {
    s32 id = *(s32 *)(av1_g_00440f64 + 4);
    s32 i;

    for (i = 0; i < o->n; i++) {
        if (o->ids[i] == id) {
            break;
        }
    }
    if (i == o->n) {
        return 1;
    }
    av1_fn_0013d4c8(o, i);
    return 1;
}
