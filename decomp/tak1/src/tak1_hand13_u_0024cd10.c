#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_004367b0[];

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* File constructor: fills in the eight corners of a cube with half size 1. */
void func_0024CD10(s32 construct, s32 priority) {
    if (priority == 0xffff && construct) {
        ps2_u128 *corner = (ps2_u128 *)av1_g_004367b0;

        *corner++ = vec_make(1.0f, 1.0f, 1.0f);
        *corner++ = vec_make(-1.0f, 1.0f, 1.0f);
        *corner++ = vec_make(1.0f, -1.0f, 1.0f);
        *corner++ = vec_make(-1.0f, -1.0f, 1.0f);
        *corner++ = vec_make(1.0f, 1.0f, -1.0f);
        *corner++ = vec_make(-1.0f, 1.0f, -1.0f);
        *corner++ = vec_make(1.0f, -1.0f, -1.0f);
        *corner++ = vec_make(-1.0f, -1.0f, -1.0f);
    }
}
