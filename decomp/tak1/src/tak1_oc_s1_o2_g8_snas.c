#include "ps2_types.h"

extern s32 av1_g_0042c910;
extern u8 *av1_fn_0030bc98(void *arg0, s32 *arg1);
extern u8 av1_g_003ff5d0[];
extern u8 av1_g_003ff698[];
extern u8 av1_g_003ff6b8[];
extern u8 av1_g_003ff760[];

void *func_00151E10(void *arg0) {
    av1_fn_0030bc98(arg0, &av1_g_0042c910);
    (*(s32 **)((u8 *)(arg0) + (0x1F0))) = (s32 *)av1_g_003ff6b8;
    (*(s32 **)((u8 *)(arg0) + (0x218))) = (s32 *)av1_g_003ff698;
    (*(s32 **)((u8 *)(arg0) + (0x51C))) = (s32 *)av1_g_003ff5d0;
    (*(s32 **)((u8 *)(arg0) + (0x30))) = (s32 *)av1_g_003ff760;
    (*(s32 *)((u8 *)(arg0) + (0x568))) = 0;
    return arg0;
}
