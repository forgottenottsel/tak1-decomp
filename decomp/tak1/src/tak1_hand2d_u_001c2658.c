#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042ad84;
extern u8 av1_g_0042c980[];
extern s32 av1_gp_0042c980;
extern void av1_fn_00190578(s32 self, f32 f0);

void func_001C2658(s32 a0, s32 a1) {
    s32 m = av1_gp_0042ad84;
    s32 n = *(s32 *)PS2_PTR(m + 0x14);
    (void)a0;
    while (n != 0) {
        s32 *mp = (s32 *)av1_g_0042c980;
        s32 obj = *(s32 *)PS2_PTR(n);
        if (obj != 0 && (*(s32 *)PS2_PTR(obj) & mp[1]) == av1_gp_0042c980
            && obj != a1 && *(u8 *)PS2_PTR(obj + 0x6cc) != 0)
            av1_fn_00190578(obj, 5.0f);
        if (n != 0) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(av1_gp_0042ad84 + 0x14);
    }
}
