#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001c4ad8(void *a0, s32 a1, s32 a2, s32 a3);
extern void av1_fn_001c4750(void *a0, s32 a1, s32 a2, s32 a3);
extern void av1_fn_001c48a8(void *a0, s32 a1);

static __inline__ s32 want1f(u8 *self, s32 cur)
{
    return (cur ^ 0x1f) == 0 || (*(s32 *)(self + 0x320) ^ 0x1f) == 0 || *(s32 *)(self + 0x18c) != 0;
}

void func_001C35C0(u8 *self)
{
    s32 cur = *(s32 *)(self + 0x318);

    if ((cur ^ 2) == 0 || (cur ^ 1) == 0) {
        av1_fn_001c4ad8(self, cur, *(s32 *)(self + 0x31c), 1);
        *(s32 *)(self + 0x360) = 0;
    } else if ((u8)want1f(self, cur)) {
        av1_fn_001c4750(self, 0x1f, 0, 1);
        *(s32 *)(self + 0x360) = 0;
    } else {
        av1_fn_001c48a8(self, 0);
        *(s32 *)(self + 0x360) = 0;
    }
    *(s32 *)(self + 0x34c) = 0;
}
