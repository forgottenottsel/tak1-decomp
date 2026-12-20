#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042c820;
extern s32 av1_g_0042c820[2];
extern s32 av1_gp_0042ad84;
extern u8 av1_g_00423ee0[];
extern s32 av1_fn_00385390(s32 a0, s32 a1, s32 a2);
extern void av1_fn_002eff58(s32 a0);

void func_00170328(void) {
    s32 m = av1_gp_0042ad84;
    s32 n = *(s32 *)PS2_PTR(m + 0x20);
    while (n != 0) {
        s32 *mp = (s32 *)av1_g_0042c820;
        s32 obj = *(s32 *)PS2_PTR(n);
        m = av1_gp_0042ad84;
        if (n != 0) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(m + 0x20);
        if ((*(s32 *)PS2_PTR(obj) & mp[1]) == av1_gp_0042c820
            && av1_fn_00385390(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(obj + 0xa4) + 0x94) + 0x20,
                               PS2_ADDR(av1_g_00423ee0), 6) == 0)
            av1_fn_002eff58(obj);
    }
}
