/* Script binding: registers a number argument by its unit. */
#include "ps2_types.h"

enum { UNIT_REAL, UNIT_INVERSE_REAL, UNIT_DEGREES, UNIT_INVERSE_DEGREES };

#define RADIANS_PER_DEGREE 0.017453292f

extern s32 av1_fn_0022b828(s32 a0, s32 a1, s32 a2, s32 a3, const void *unit, void *read, void *write, s32 b1, s32 b2, s32 b3);
extern s32 av1_fn_0022b928(s32 a0, s32 a1, s32 a2, s32 a3, const void *unit, void *read, void *write, u32 scale, s32 b1, s32 b2, s32 b3);
extern u8 av1_g_00428468[]; /* "real" */
extern u8 av1_g_00428470[]; /* "1/real" */
extern u8 av1_g_00428478[]; /* "deg" */
extern u8 av1_g_00428480[]; /* "1/deg" */
extern u8 av1_g_0022fce0[];
extern u8 av1_g_0022f8c8[];
extern u8 av1_g_0022fce8[];
extern u8 av1_g_0022fcf8[];
extern u8 av1_g_0022fd10[];

static __inline__ u32 float_bits(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return b.u;
}

/* Registers a number of the given unit. The two degree units also pass the factor that turns them into radians. */
s32 func_0022B4A0(s32 a0, s32 a1, s32 a2, s32 a3, s32 unit, s32 b1, s32 b2, s32 b3) {
    switch (unit) {
    case UNIT_REAL:
        return av1_fn_0022b828(a0, a1, a2, a3, av1_g_00428468, av1_g_0022fce0, av1_g_0022fce0, b1, b2, b3);
    case UNIT_INVERSE_REAL:
        return av1_fn_0022b828(a0, a1, a2, a3, av1_g_00428470, av1_g_0022f8c8, av1_g_0022f8c8, b1, b2, b3);
    case UNIT_DEGREES:
        return av1_fn_0022b928(a0, a1, a2, a3, av1_g_00428478, av1_g_0022fce8, av1_g_0022fcf8, float_bits(RADIANS_PER_DEGREE), b1, b2, b3);
    case UNIT_INVERSE_DEGREES:
        return av1_fn_0022b928(a0, a1, a2, a3, av1_g_00428480, av1_g_0022fd10, av1_g_0022fd10, float_bits(RADIANS_PER_DEGREE), b1, b2, b3);
    }
    return 0;
}
