#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042ad84[];
extern s32 av1_g_0042c820[];
extern s32 av1_gp_0042c820;
extern s32 av1_gp_0042ad84;

void func_0017AE70(void) {
    s32 n = *(s32 *)PS2_PTR(av1_g_0042ad84[0] + 20);
    s32 *flt;
    if (n == 0) {
        return;
    }
    flt = av1_g_0042c820;
    do {
        s32 o = *(s32 *)PS2_PTR(n);
        if (o != 0 && (*(s32 *)PS2_PTR(o) & flt[1]) == av1_gp_0042c820) {
            switch (*(s32 *)PS2_PTR(o + 616)) {
            case 82:
                *(s32 *)PS2_PTR(o + 352) = (*(s32 *)PS2_PTR(o + 352) & 0xffffff) | 0x40000000;
                *(s32 *)PS2_PTR(o + 1160) = 3;
                break;
            case 29:
                *(s32 *)PS2_PTR(o + 352) = (*(s32 *)PS2_PTR(o + 352) & 0xffffff) | 0x10000000;
                *(s32 *)PS2_PTR(o + 1160) = 3;
                break;
            default:
                *(s32 *)PS2_PTR(o + 352) = (*(s32 *)PS2_PTR(o + 352) & 0xffffff) | 0x40000000;
                *(s32 *)PS2_PTR(o + 1160) = 5;
                break;
            }
        }
        if (n != 0) {
            n = *(s32 *)PS2_PTR(n + 20);
        } else {
            n = *(s32 *)PS2_PTR(av1_gp_0042ad84 + 20);
        }
    } while (n != 0);
}
