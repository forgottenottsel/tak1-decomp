#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042ad84;
extern s32 av1_fn_00143088(s32 a0, s32 a1);

s32 func_00141E38(s32 a0) {
    s32 n;
    s32 cnt = 0;
    n = *(s32 *)PS2_PTR(av1_g_0042ad84 + 0x14);
    while (n != 0) {
        s32 hit = av1_fn_00143088(a0, *(s32 *)PS2_PTR(n));
        s32 g = av1_g_0042ad84;
        if (hit) cnt++;
        if (n) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(g + 0x14);
    }
    return (cnt << 6) | ((((cnt << 6) ^ 0xf) + 1) & 0xf);
}
