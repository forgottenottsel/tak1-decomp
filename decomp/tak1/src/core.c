#include "ps2_types.h"

/* Byte-matched Avalanche v1 (Tak 1, SLUS-20519) core field setters and accessors. */

void av1_set_pair_0_4(s32 *p, s32 a, s32 b) {
    p[0] = a;
    p[1] = b;
}

void av1_set_field_0(s32 *p, s32 v) {
    p[0] = v;
}

void av1_set_field_1(s32 *p, s32 v) {
    p[1] = v;
}

void av1_set_field_2(s32 *p, s32 v) {
    p[2] = v;
}

s32 av1_get_const_a0(void) {
    return 0xa0;
}
