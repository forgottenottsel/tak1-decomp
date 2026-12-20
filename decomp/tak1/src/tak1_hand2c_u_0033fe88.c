#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042d2c4;
extern s32 av1_g_0042d2c8[];
extern s32 av1_g_0042d2c4[];
extern s32 av1_gp_0042d2c8;

void func_0033FE88(s32 a0) {
    s32 p;
    if (*(u8 *)PS2_PTR(a0 + 412) == 0) return;
    if (av1_gp_0042d2c4 == a0) {
        if (av1_g_0042d2c8[0] == a0) {
            av1_g_0042d2c4[1] = 0; /* {head,tail} pair at 0x42d2c4 */
            av1_gp_0042d2c4 = 0;
            return;
        }
        av1_gp_0042d2c4 = *(s32 *)PS2_PTR(a0 + 404);
        return;
    }
    p = av1_gp_0042d2c4;
    while (*(s32 *)PS2_PTR(p + 404) != a0) {
        p = *(s32 *)PS2_PTR(p + 404);
        if (p == 0) return;
    }
    if (av1_gp_0042d2c8 == a0) av1_gp_0042d2c8 = p;
    *(s32 *)PS2_PTR(p + 404) = *(s32 *)PS2_PTR(a0 + 404);
}
