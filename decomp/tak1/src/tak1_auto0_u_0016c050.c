#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042b988;
extern void av1_fn_0034e128(s32 a0);

void func_0016C050(void) {
    s32 p = av1_g_0042b988;
    s32 q = p + 0xc8;

    s32 n = (*(s32 *)PS2_PTR(q + 0x80) != 0) + *(s32 *)PS2_PTR(p + 0x174);

    if (n > 0) {
        av1_fn_0034e128(q);
    }
}
