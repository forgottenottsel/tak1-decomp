#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c8e0;
extern u8 *av1_fn_00324b80(void *arg0, s32 *arg1);
extern u8 av1_g_00400470[];
extern u8 av1_g_00400450[];
extern u8 av1_g_00400518[];

void *func_0019F1B0(void *arg0) {
    av1_fn_00324b80(arg0, &av1_g_0042c8e0);
    (*(s32 **)((u8 *)(arg0) + (0x1f0))) = (s32 *)av1_g_00400470;
    (*(s32 **)((u8 *)(arg0) + (0x218))) = (s32 *)av1_g_00400450;
    (*(s32 **)((u8 *)(arg0) + (0x30))) = (s32 *)av1_g_00400518;
    return arg0;
}
