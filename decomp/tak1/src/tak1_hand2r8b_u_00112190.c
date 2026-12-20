#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00421628;
extern u8 av1_g_00420bb8[];
extern u8 av1_g_00420bc8[];
extern u8 av1_g_00420bd8[];
extern u8 av1_g_00420be0[];
extern u8 av1_g_00420bf0[];
extern u8 av1_g_00420bf8[];
extern s32 av1_fn_001238f8(void *a0, const char *a1);

s32 func_00112190(void) {
    if (av1_fn_001238f8((u8 *)PS2_PTR(av1_g_00421628) + 0x104, (const char *)av1_g_00420bb8) != 0) {
        return 1;
    }
    if (av1_fn_001238f8((u8 *)PS2_PTR(av1_g_00421628) + 0x104, (const char *)av1_g_00420bc8) != 0) {
        return 1;
    }
    if (av1_fn_001238f8((u8 *)PS2_PTR(av1_g_00421628) + 0x104, (const char *)av1_g_00420bd8) != 0) {
        return 1;
    }
    if (av1_fn_001238f8((u8 *)PS2_PTR(av1_g_00421628) + 0x104, (const char *)av1_g_00420be0) != 0) {
        return 1;
    }
    if (av1_fn_001238f8((u8 *)PS2_PTR(av1_g_00421628) + 0x104, (const char *)av1_g_00420bf0) != 0) {
        return 1;
    }
    return av1_fn_001238f8((u8 *)PS2_PTR(av1_g_00421628) + 0x104, (const char *)av1_g_00420bf8) != 0;
}
