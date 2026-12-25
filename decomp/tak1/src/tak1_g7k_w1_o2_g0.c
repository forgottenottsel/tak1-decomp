#include "ps2_types.h"

extern u8 av1_g_00441308[];
extern void av1_fn_0021d098(s32 a0);
extern void av1_fn_002a0a68(u8 *node, s32 a1);

void func_002A09E0(s32 a0) {
    u8 *node;
    if (av1_g_00441308[0x4d] == 0) {
        return;
    }
    for (node = *(u8 **)(av1_g_00441308 + 0x14); node != (u8 *)0; node = *(u8 **)node) {
        u32 flags = *(u32 *)(node + 0x10);
        if ((flags & 1) != 0) {
            if ((flags & 8) != 0) {
                switch (flags & 8) {
                case 8:
                    av1_fn_002a0a68(node, a0);
                    break;
                }
            }
        }
    }
}
void func_002B91D0(u8 *a0) {
    u32 i;
    if (*(u32 *)(*(u8 **)(a0 + 0x1c) + 0x14) != 0) {
        for (i = 0; i < *(u32 *)(*(u8 **)(a0 + 0x1c) + 0x14); i++) {
            if ((*(u8 **)(a0 + 0x2c))[i] == 5) {
                av1_fn_0021d098(*(s32 *)(*(u8 **)(a0 + 0x28) + i * 4));
            }
        }
    }
}
