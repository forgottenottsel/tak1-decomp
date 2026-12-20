#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c930;
extern u8 *av1_fn_0030bc98(void *arg0, s32 *arg1);
extern u8 av1_g_003fe4e0[];
extern u8 av1_g_003fe4c0[];
extern u8 av1_g_003fe3f8[];
extern u8 av1_g_003fe588[];

void *func_001992D0(void *arg0) {
    av1_fn_0030bc98(arg0, &av1_g_0042c930);
    (*(s32 **)((u8 *)(arg0) + (0x1f0))) = (s32 *)av1_g_003fe4e0;
    (*(s32 **)((u8 *)(arg0) + (0x218))) = (s32 *)av1_g_003fe4c0;
    (*(s32 **)((u8 *)(arg0) + (0x51c))) = (s32 *)av1_g_003fe3f8;
    (*(s32 **)((u8 *)(arg0) + (0x30))) = (s32 *)av1_g_003fe588;
    return arg0;
}
