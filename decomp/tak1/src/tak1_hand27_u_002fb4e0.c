#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_gp_0042b01c;  /* strength of gravity */
extern u8 av1_g_0042ce80[16]; /* the way things fall, a vector of length 1 */
extern u8 av1_g_0042ce90[16]; /* gravity, a vector */

#define VECTOR(global) (*(ps2_u128 *)(void *)(global))

static __inline__ f32 length(ps2_u128 v) {
    ps2_u128 one, squares, sum;
    f32 squared, size;
    s32 bits;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(squared, sum);
    PS2_FPU_SQRT_S(squared, squared);
    PS2_FPU_MFC1(bits, squared);
    PS2_FPU_MTC1(size, bits);
    return size;
}
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, k);
    return v;
}

/* Sets gravity: its strength, its way and the vector itself. */
void func_002FB4E0(ps2_u128 gravity) {
    f32 strength = length(gravity);
    av1_gp_0042b01c = strength;
    VECTOR(av1_g_0042ce80) = scaled(gravity, 1.0f / strength);
    VECTOR(av1_g_0042ce90) = scaled(VECTOR(av1_g_0042ce80), strength);
}
