#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00188fc0(void *a0, s32 a1);
extern s32 av1_g_003e2828[];
extern u32 av1_fn_002dcd88(void *a0, s32 a1, u8 *a2);
extern void av1_fn_002dd0b8(void *a0, s32 a1, s32 a2);

void func_00189A38(u8 *self)
{
    s32 i;
    u8 b;

    for (i = 0; i < 6; i++) {
        av1_fn_00188fc0(self, i);
    }
    for (i = 0; (u32)i < 13; i++) {
        av1_fn_002dcd88(self, av1_g_003e2828[i], &b);
        av1_fn_002dd0b8(self, b, 0);
    }
    self[0x811] = 0;
}
