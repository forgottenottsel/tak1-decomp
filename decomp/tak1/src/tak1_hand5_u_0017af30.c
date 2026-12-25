#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00380e38(s32 *dst, s32 val, u32 len);
extern s32 av1_gp_0042ad84;
extern s32 av1_g_0042ad84;
extern u8 av1_g_0042c820[8];
extern s32 av1_gp_0042c820;
extern u8 av1_g_004240a8[];
extern s32 av1_fn_002be530(s32 a0, s32 a1, s32 a2);
extern void av1_fn_002bdf98(s32 a0, s32 a1, s32 a2);

void func_0017AF30(s32 a0, s32 a1) {
    s32 cnt[3];
    s32 m;
    s32 n;
    av1_fn_00380e38(cnt, 0, 0xc);
    n = *(s32 *)PS2_PTR(av1_g_0042ad84 + 0x14);
    while (n != 0) {
        s32 *mp = (s32 *)av1_g_0042c820;
        s32 obj = *(s32 *)PS2_PTR(n);
        if (obj != 0 && (*(s32 *)PS2_PTR(obj) & mp[1]) == av1_gp_0042c820
            && *(s32 *)PS2_PTR(obj + 0x268) == 0x68) {
            u32 k = av1_fn_002be530(*(s32 *)PS2_PTR(obj + 0xa4), 3, PS2_ADDR(av1_g_004240a8)) - 1;
            if (k < 3) cnt[k]++;
        }
        m = av1_gp_0042ad84;
        if (n != 0) n = *(s32 *)PS2_PTR(n + 0x14);
        else n = *(s32 *)PS2_PTR(m + 0x14);
    }
    av1_fn_002bdf98(a0, a1, cnt[2]);
    av1_fn_002bdf98(a0, a1, cnt[1]);
    av1_fn_002bdf98(a0, a1, cnt[0]);
}
