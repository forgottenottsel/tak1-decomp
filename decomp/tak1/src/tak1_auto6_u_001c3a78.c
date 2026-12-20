#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0040d028[];
extern void av1_fn_001c3ad8(void *a0, s32 a1);

struct Sub1C3A78 {
    s32 flags;
    s32 pad[2];
};

struct Obj1C3A78 {
    u8 pad[0x21c];
    struct Sub1C3A78 arr[6];
};

void func_001C3A78(u8 *a0, s32 i)
{
    if ((((const struct Sub1C3A78 *)av1_g_0040d028)[i].flags & 0x2000) &&
        ((struct Obj1C3A78 *)a0)->arr[i].flags != 0) {
        a0[0x348] = 1;
        *(s32 *)(a0 + 0x330) = i;
        *(s32 *)(a0 + 0x334) = 0;
        av1_fn_001c3ad8(a0, i);
    }
}
