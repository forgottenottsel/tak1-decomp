#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c940;
extern u8 *av1_fn_0030bc98(void *arg0, s32 *arg1);
extern u8 av1_g_004007c8[];
extern u8 av1_g_004007a8[];
extern u8 av1_g_004006e0[];
extern u8 av1_g_00400870[];

void *func_0019CCA8(void *arg0) {
    av1_fn_0030bc98(arg0, &av1_g_0042c940);
    (*(s32 **)((u8 *)(arg0) + (0x1f0))) = (s32 *)av1_g_004007c8;
    (*(s32 **)((u8 *)(arg0) + (0x218))) = (s32 *)av1_g_004007a8;
    (*(s32 **)((u8 *)(arg0) + (0x51c))) = (s32 *)av1_g_004006e0;
    (*(s32 **)((u8 *)(arg0) + (0x30))) = (s32 *)av1_g_00400870;
    (*(u8 *)((u8 *)(arg0) + (0x5a0))) = 1;
    (*(s32 *)((u8 *)(arg0) + (0x5b8))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x568))) = 0;
    (*(u8 *)((u8 *)(arg0) + (0x5b0))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x5ac))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x5b4))) = 0;
    return arg0;
}
