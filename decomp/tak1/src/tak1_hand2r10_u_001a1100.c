#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c8f0;
extern u8 *av1_fn_00324b80(void *arg0, s32 *arg1);
extern u8 av1_g_003fedd0[];
extern u8 av1_g_003fedb0[];
extern u8 av1_g_003fee78[];

static __inline__ void elem_1a1100(s32 *p) { *p = 0; }

void *func_001A1100(void *arg0) {
    s32 *p;
    s32 i;
    av1_fn_00324b80(arg0, &av1_g_0042c8f0);
    (*(s32 **)((u8 *)(arg0) + (0x1f0))) = (s32 *)av1_g_003fedd0;
    (*(s32 **)((u8 *)(arg0) + (0x218))) = (s32 *)av1_g_003fedb0;
    (*(s32 **)((u8 *)(arg0) + (0x30))) = (s32 *)av1_g_003fee78;
    for (i = 1, p = (s32 *)((u8 *)arg0 + 0x4b8); i >= 0; i--, p -= 6) {
        elem_1a1100(p);
    }
    return arg0;
}
