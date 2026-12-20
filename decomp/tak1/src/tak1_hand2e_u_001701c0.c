#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(void);
extern s32 av1_gp_0042ad84;
extern s32 av1_g_0042c820[];
extern s32 av1_gp_0042c820;
extern s32 av1_g_0042c8b0[];
extern s32 av1_gp_0042c8b0;

void func_001701C0(void) {
    f32 t = av1_fn_002be0f8();
    s32 m = av1_gp_0042ad84;
    s32 n = *(s32 *)PS2_PTR(m + 0x20);
    while (n != 0) {
        s32 *mp = (s32 *)av1_g_0042c820;
        s32 *mq = (s32 *)av1_g_0042c8b0;
        s32 obj = *(s32 *)PS2_PTR(n);
        m = av1_gp_0042ad84;
        if (n != 0) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(m + 0x20);
        if ((*(s32 *)PS2_PTR(obj) & mp[1]) == av1_gp_0042c820
            && (*(s32 *)PS2_PTR(obj) & mq[1]) == av1_gp_0042c8b0) {
            if (t == 0.001f) *(u8 *)PS2_PTR(obj + 0x4cc) = 1;
            else *(u8 *)PS2_PTR(obj + 0x4cc) = 0;
            *(f32 *)PS2_PTR(obj + 0x4d0) = t;
        }
    }
}
