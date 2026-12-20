#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042c890;
extern s32 av1_g_0042c890[2];
extern s32 av1_gp_0042ad84;
extern s32 av1_g_0042ad84;
extern void av1_fn_002dc8b8(s32 a0, f32 f12);

void func_0017ADE0(void) {
    s32 m = av1_g_0042ad84;
    s32 n = *(s32 *)PS2_PTR(m + 0x14);
    while (n != 0) {
        s32 *mp = (s32 *)av1_g_0042c890;
        s32 obj = *(s32 *)PS2_PTR(n);
        if (obj != 0 && (*(s32 *)PS2_PTR(obj) & mp[1]) == av1_gp_0042c890)
            av1_fn_002dc8b8(obj, 0.0f);
        m = av1_gp_0042ad84;
        if (n != 0) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(m + 0x14);
    }
}
