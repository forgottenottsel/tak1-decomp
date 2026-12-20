#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042ad84;
extern u32 av1_g_0042c980;
extern u32 av1_g_0042c984;
extern s32 av1_fn_00331600(s32 n);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);

void func_0017ACC8(s32 a0, s32 a1) {
    s32 list[8];
    s32 cnt = 0;
    s32 n;
    s32 o;
    s32 sel;
    n = *(s32 *)PS2_PTR(av1_g_0042ad84 + 0x2c);
    for (; n != 0;) {
        s32 g = av1_g_0042ad84;
        o = *(s32 *)PS2_PTR(n);
        if ((*(u32 *)PS2_PTR(o) & av1_g_0042c984) == av1_g_0042c980 && *(s32 *)PS2_PTR(o + 0x268) == 0xb5) {
            list[cnt++] = o;
        }
        if (n) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(g + 0x2c);
    }
    sel = 0;
    if (cnt) sel = list[av1_fn_00331600(cnt)];
    av1_fn_002bdf98(a0, a1, sel);
}
