#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define DIRECTIONS 12

static inline ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Length of a vector, as the bits of a float. */
static inline s32 length_bits(ps2_u128 v) {
    ps2_u128 one, squares, acc;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY(acc, squares);
    PS2_VU0J_MADDZK(squares, one, acc, squares);
    PS2_VU0J_QMFC2(length, squares);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}

static inline f32 vec_length(ps2_u128 v) {
    f32 length;
    PS2_FPU_MTC1(length, length_bits(v));
    return length;
}

static inline ps2_u128 vec_scale(ps2_u128 v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, k);
    return v;
}

static inline void normalize(ps2_u128 *v) { *v = vec_scale(*v, 1.0f / vec_length(*v)); }

/* Fills a table of 12 probe directions, all of length 1. */
extern "C" void func_00223AF8(ps2_u128 *out) {
    s32 i;
    out[0] = vec_make(0.0f, 1.0f, 0.0f);
    out[1] = vec_make(0.0f, -1.0f, 0.0f);
    out[2] = vec_make(1.0f, 0.0f, 0.0f);
    out[3] = vec_make(-1.0f, 0.0f, 0.0f);
    out[4] = vec_make(1.0f, 1.0f, 1.0f);
    out[5] = vec_make(-1.0f, 1.0f, 1.0f);
    out[6] = vec_make(1.0f, -1.0f, 1.0f);
    out[7] = vec_make(-1.0f, -1.0f, 1.0f);
    out[8] = vec_make(0.0f, 1.0f, 0.0f);
    out[9] = vec_make(-1.0f, 0.0f, 0.0f);
    out[10] = vec_make(0.0f, -1.0f, 0.0f);
    out[11] = vec_make(-1.0f, 0.0f, 0.0f);
    for (i = 0; i < DIRECTIONS; i++) {
        normalize(&out[i]);
        out[i] = vec_scale(out[i], 1.0f);
    }
}
