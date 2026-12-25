/* Script binding: registers a number argument by its scale. */
#include "ps2_types.h"

#define RADIANS_PER_DEGREE 0.017453292f

extern s32 av1_fn_0022b828(s32 a0, s32 a1, s32 a2, s32 a3, const void *unit, void *read, void *write, s32 b1, s32 b2, s32 b3);
extern s32 av1_fn_0022b928(s32 a0, s32 a1, s32 a2, s32 a3, const void *unit, void *read, void *write, u32 scale, s32 b1, s32 b2, s32 b3);
extern u8 av1_g_00428468[]; /* "real" */
extern u8 av1_g_00428470[]; /* "1/real" */
extern u8 av1_g_00428478[]; /* "deg" */
extern u8 av1_g_00428480[]; /* "1/deg" */
extern u8 av1_g_00428488[]; /* "*1/%g" */
extern u8 av1_g_00428490[]; /* "*%g" */
extern char av1_g_00436730[]; /* unit name being written */
extern s32 av1_fn_003821d0(char *text, const char *format, ...); /* sprintf */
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

/* Registers a number that is multiplied by the scale when read, or divided by it. Scales other than 1 and degrees get a
   unit name made from the number. */
s32 func_0022B5C0(s32 a0, s32 a1, s32 a2, s32 a3, f32 scale, s32 inverse, s32 b1, s32 b2, s32 b3) {
    if (scale == 1.0f) {
        if (inverse) return av1_fn_0022b828(a0, a1, a2, a3, av1_g_00428470, av1_g_0022f8c8, av1_g_0022f8c8, b1, b2, b3);
        return av1_fn_0022b828(a0, a1, a2, a3, av1_g_00428468, av1_g_0022fce0, av1_g_0022fce0, b1, b2, b3);
    }
    if (scale == RADIANS_PER_DEGREE) {
        if (inverse) {
            return av1_fn_0022b928(a0, a1, a2, a3, av1_g_00428480, av1_g_0022fd10, av1_g_0022fd10, float_bits(scale), b1, b2, b3);
        }
        return av1_fn_0022b928(a0, a1, a2, a3, av1_g_00428478, av1_g_0022fce8, av1_g_0022fcf8, float_bits(scale), b1, b2, b3);
    }
    if (inverse) {
        av1_fn_003821d0(av1_g_00436730, (const char *)av1_g_00428488, (double)scale);
        return av1_fn_0022b928(a0, a1, a2, a3, av1_g_00436730, av1_g_0022fd10, av1_g_0022fd10, float_bits(scale), b1, b2, b3);
    }
    av1_fn_003821d0(av1_g_00436730, (const char *)av1_g_00428490, (double)scale);
    return av1_fn_0022b928(a0, a1, a2, a3, av1_g_00436730, av1_g_0022fce8, av1_g_0022fcf8, float_bits(scale), b1, b2, b3);
}
