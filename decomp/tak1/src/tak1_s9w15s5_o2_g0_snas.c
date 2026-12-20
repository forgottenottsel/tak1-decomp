#include "ps2_types.h"

extern u8 av1_s9w15s5_g_00416470[];
extern void *av1_s9w15s5_fn_00339598(u8 *a0);
extern void av1_s9w15s5_fn_0033f410(u8 *a0);
extern void av1_s9w15s5_fn_0033f5a8(u8 *a0, u8 *a1);
extern void av1_s9w15s5_fn_00343a58(u8 *a0);

void * av1_s9w15s5_00342c80(u8 *a0) {
    u8 *s0;
    u8 *s3;
    s32 s1;

    s1 = 7;
    s0 = a0 + 0x1d0;
    av1_s9w15s5_fn_00339598(a0);
    *(u8 **)(a0 + 0x10) = av1_s9w15s5_g_00416470;
    av1_s9w15s5_fn_0033f410(a0 + 0x20);
    do {
        s1 -= 1;
        av1_s9w15s5_fn_00343a58(s0);
        s0 += 0x200;
    } while (s1 != -1);
    s3 = a0 + 0x20;
    s0 = a0 + 0x1d0;
    s1 = 7;
    do {
        av1_s9w15s5_fn_0033f5a8(s3, s0);
        s1 -= 1;
        s0 += 0x200;
    } while (s1 >= 0);
    return a0;
}
