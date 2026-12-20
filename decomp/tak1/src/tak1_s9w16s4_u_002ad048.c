#include "ps2_types.h"

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} av1_b4_t;

extern u8 av1_s9w16s4_g_0044112c[];
extern void av1_s9w16s4_fn_002ad1c8();

void av1_s9w16s4_002ad048(s32 arg0, av1_b4_t arg1, s32 arg2, s32 arg3) {
    av1_b4_t t1;
    av1_b4_t t2;

    t1 = *(av1_b4_t *)av1_s9w16s4_g_0044112c;
    t2 = arg1;
    av1_s9w16s4_fn_002ad1c8(arg0 | 0x40, t1, t2, arg2, arg3);
}
