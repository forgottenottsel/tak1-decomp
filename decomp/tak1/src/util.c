#include "ps2_types.h"

/* Byte-matched Avalanche v1 (Tak 1, SLUS-20519) utility helpers. */

void av1_set_u16_0(u16 *p, u16 v) {
    p[0] = v;
}

void av1_set_u8_8(u8 *p, u8 v) {
    p[8] = v;
}

f32 av1_identity_f32(f32 x) {
    return x;
}

s32 av1_ret_one(void) {
    return 1;
}

void av1_clear_field_0(s32 *p) {
    p[0] = 0;
}
