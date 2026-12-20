#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042ad84;
extern u32 av1_arr_0042c890[];
extern u32 av1_g_0042c890;

s32 func_0014A208(s32 a0, s32 a1) {
    s32 n;
    s32 o;
    u32 *tbl;
    n = *(s32 *)PS2_PTR(av1_g_0042ad84 + 0x2c);
    for (; n != 0;) {
        s32 g = av1_g_0042ad84;
        tbl = av1_arr_0042c890;
        o = *(s32 *)PS2_PTR(n);
        if (o != a0 && (*(u32 *)PS2_PTR(o) & tbl[1]) == av1_g_0042c890 &&
            *(s32 *)PS2_PTR(o + 0x4e8) == a1) return 1;
        if (n) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(g + 0x2c);
    }
    return 0;
}
