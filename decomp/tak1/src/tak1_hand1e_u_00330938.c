#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_003303f8(s32, u32);
extern s32 av1_fn_00331230(s32, s32);
extern u8 av1_g_0041e8a9[];
extern u8 av1_gp_0042b801;
extern s32 av1_fn_00330660(s32, s32, s32);

s32 func_00330938(s32 a0, s32 a1, u32 a2) {
    u8 *s = (u8 *)PS2_PTR(a1);
    u8 *p = s + 1;
    u32 n;
    n = av1_fn_003303f8(PS2_ADDR(p), a2 - 1);
    *(s32 *)PS2_PTR(a0) = av1_fn_00331230(PS2_ADDR(p), n);
    p += n;
    while ((u32)(p - s) < a2) {
        if (*p == '/' && p[1] == '>') {
            p += 2;
            av1_gp_0042b801 = 1;
            return p - s;
        }
        if (*p == '>') {
            p++;
            return p - s;
        }
        if (av1_g_0041e8a9[*p] & 8) {
            p += av1_fn_00330660(a0, PS2_ADDR(p), a2 - (p - s));
        }
    }
    return 0;
}
