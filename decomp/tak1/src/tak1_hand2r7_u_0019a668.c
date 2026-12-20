#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c8d0;
extern u8 *av1_fn_00324b80(void *arg0, s32 *arg1);
extern u8 av1_g_003ff060[];
extern u8 av1_g_003ff040[];
extern u8 av1_g_003ff108[];

void *func_0019A668(void *arg0) {
    av1_fn_00324b80(arg0, &av1_g_0042c8d0);
    (*(s32 **)((u8 *)(arg0) + (0x1f0))) = (s32 *)av1_g_003ff060;
    (*(s32 **)((u8 *)(arg0) + (0x218))) = (s32 *)av1_g_003ff040;
    (*(s32 **)((u8 *)(arg0) + (0x30))) = (s32 *)av1_g_003ff108;
    return arg0;
}
