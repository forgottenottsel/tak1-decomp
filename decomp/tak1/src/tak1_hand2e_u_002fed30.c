#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042ad84;
extern u8 av1_g_0042c820[];
extern s32 av1_gp_0042c820;
extern s32 av1_fn_00385298(s32 s1, s32 s2);

s32 func_002FED30(s32 a0) {
    s32 m = av1_gp_0042ad84;
    s32 n = *(s32 *)PS2_PTR(m + 0x2c);
    while (n != 0) {
        s32 *mp = (s32 *)av1_g_0042c820;
        s32 obj = *(s32 *)PS2_PTR(n);
        if ((*(s32 *)PS2_PTR(obj) & mp[1]) == av1_gp_0042c820
            && av1_fn_00385298(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(obj + 0xa4) + 0x94) + 0x20, a0) == 0)
            return obj;
        m = av1_gp_0042ad84;
        if (n != 0) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(m + 0x2c);
    }
    n = *(s32 *)PS2_PTR(m + 0x20);
    while (n != 0) {
        s32 *mp = (s32 *)av1_g_0042c820;
        s32 obj = *(s32 *)PS2_PTR(n);
        if ((*(s32 *)PS2_PTR(obj) & mp[1]) == av1_gp_0042c820
            && av1_fn_00385298(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(obj + 0xa4) + 0x94) + 0x20, a0) == 0)
            return obj;
        if (n != 0) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(av1_gp_0042ad84 + 0x20);
    }
    return 0;
}
