#include "ps2_types.h"

extern u8 *g_00421628;
extern u8 *g_00421F38;

void func_00111FC0(u8 *a0) {
    if (*(s32 *)(g_00421628 + 0xac) > 0) {
        s32 state = *(s32 *)(*(u8 **)(g_00421F38 + 0x21c) + 0x20);
        if (state != 5 && state != 1) {
            u8 *vtbl = *(u8 **)(a0 + 8);
            (*(void (**)(u8 *))(vtbl + 0x4c))(a0 + *(s16 *)(vtbl + 0x48));
            if (*(s32 *)(g_00421628 + 0xac) == 5 &&
                (*(s32 (**)(u8 *))(*(u8 **)(a0 + 8) + 0x144))(
                    a0 + *(s16 *)(*(u8 **)(a0 + 8) + 0x140)) == 0) {
                *(s32 *)(g_00421628 + 0xac) -= 2;
            } else {
                if (*(s32 *)(g_00421628 + 0xac) == 6) {
                    *(s32 *)(g_00421628 + 0xac) = 2;
                } else {
                    *(s32 *)(g_00421628 + 0xac) -= 1;
                }
            }
            {
                u8 *obj = *(u8 **)(g_00421F38 + 0x38c8);
                u8 *ovtbl = *(u8 **)(obj + 8);
                (*(void (**)(u8 *))(ovtbl + 0x14))(obj + *(s16 *)(ovtbl + 0x10));
            }
        }
    }
}
