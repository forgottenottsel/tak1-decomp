#include "ps2_types.h"

extern s32 av1_s9w9s6_fn_0021ac68(void);
extern s32 av1_s9w9s6_fn_0021b2b8(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_s9w9s6_fn_00361168(s32 a0);
extern void av1_s9w9s6_fn_00221478(s32 a0);

s32 av1_s9w9s6_0021aa70(s32 a0, s32 a1, s32 a2) {
    s32 res;

    res = av1_s9w9s6_fn_0021ac68();
    if (res == 0) {
        av1_s9w9s6_fn_00221478(a1);
        return 0;
    }
    if (av1_s9w9s6_fn_0021b2b8(res, a0, a1, a2) != 0) {
        return res;
    } else {
        return 0;
    }
}
extern s32 av1_s9w9s6_g_003e72f0[][4];

void av1_s9w9s6_003576d8(register void *a0, s32 a1) {
    s32 tmp;

    tmp = av1_s9w9s6_fn_00361168(av1_s9w9s6_g_003e72f0[a1][0]);
    if (av1_s9w9s6_fn_00361168(av1_s9w9s6_g_003e72f0[*(s32 *)((u8 *)a0 + 0x3c)][0]) < tmp) {
        *(s32 *)((u8 *)a0 + 0x3c) = a1;
    }
}
