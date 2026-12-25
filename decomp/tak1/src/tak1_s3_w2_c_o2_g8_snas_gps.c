#include "ps2_types.h"

extern s32 av1_fn_00287350(s32 a0);
extern s32 av1_fn_00287390(s32 a0);
extern s32 av1_gp_0042ccd8;
extern volatile s32 av1_g_0042ccdc;

s32 *func_002874F8(s32 a0) {
    av1_gp_0042ccd8 = av1_fn_00287350(a0);
    if (av1_gp_0042ccd8 != 0) {
        av1_g_0042ccdc = 0;
    } else {
        av1_g_0042ccdc = av1_fn_00287390(a0);
    }
    if (av1_gp_0042ccd8 != 0 || av1_g_0042ccdc != 0) {
        return &av1_gp_0042ccd8;
    }
    return 0;
}
