#include "ps2_types.h"

extern s64 av1_s9w9s1_g_0042cb48[];
extern s32 av1_s9w9s1_gp_00427eb0;
extern u8 *av1_s9w9s1_gp_00427ea0;

struct av1_s9w9s1_st_bf8 {
    s32 arr[0x1d0 / 4];
    s64 f1d0;
    u8 pad[0x228 - 0x1d8];
};

void av1_s9w9s1_00220bf8(s32 arg0) {
    s32 sp4;

    sp4 = (s32)(av1_s9w9s1_g_0042cb48[0] - ((struct av1_s9w9s1_st_bf8 *)av1_s9w9s1_gp_00427ea0)[arg0].f1d0);
    if (sp4 < 0) {
        sp4 = 0;
    }
    ((struct av1_s9w9s1_st_bf8 *)av1_s9w9s1_gp_00427ea0)[arg0].arr[av1_s9w9s1_gp_00427eb0] =
        ((struct av1_s9w9s1_st_bf8 *)av1_s9w9s1_gp_00427ea0)[arg0].arr[av1_s9w9s1_gp_00427eb0] + sp4;
}
