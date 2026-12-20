#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00440d10[];
extern s32 av1_fn_002a44c8(u32 key);

typedef struct {
    u8 pad0[0x130];
    u8 f130;
    u8 pad131;
    u16 f132;
} G440d10_4438;

u32 func_002A4438(void) {
    if (((G440d10_4438 *)av1_g_00440d10)->f132 > 0x9fffU) {
        ((G440d10_4438 *)av1_g_00440d10)->f130 = 1U;
        ((G440d10_4438 *)av1_g_00440d10)->f132 = 0x9000U;
    }
    while (av1_fn_002a44c8((u32)((G440d10_4438 *)av1_g_00440d10)->f132) != 0) {
        ((G440d10_4438 *)av1_g_00440d10)->f132 = (u16)(((G440d10_4438 *)av1_g_00440d10)->f132 + 1U);
    }
    return (u32)(((G440d10_4438 *)av1_g_00440d10)->f132++);
}
