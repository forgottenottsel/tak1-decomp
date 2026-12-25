#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cef0(f32 x);          /* expf */
extern f32 av1_fn_0037d440(f32 x, f32 y);   /* powf */
extern s32 av1_fn_002126d0(f32 x);

/* The C++ maths functions for floats. */
static __inline__ f32 exponential(f32 x) { return av1_fn_0037cef0(x); }
static __inline__ f32 power_of(f32 x, f32 y) { return av1_fn_0037d440(x, y); }

typedef enum { SHAPE_LINEAR, SHAPE_SQUARE, SHAPE_EXPONENTIAL, SHAPE_POWER } Shape;

/* Fills a table with an odd curve: the right half rises from 0 to 1 by the given shape, the left half mirrors it below 0.
 * dead and full are the percentages at the middle and at the end that stay 0 and 1. */
s32 func_002D6A90(s32 unused, f32 *table, u32 count, s32 shape, f32 power, f32 dead, f32 full) {
    s32 half = (s32)(count >> 1);
    f32 n = (f32)half;
    f32 t = 0.0f;
    s32 dead_end = av1_fn_002126d0(n * dead * 0.01f);
    s32 full_start = half - av1_fn_002126d0(n * full * 0.01f);
    f32 step = 1.0f / ((n - 1.0f) * (100.0f - dead - full) * 0.01f);
    f32 value;
    s32 i;
    (void)unused;
#if !defined(__mips__)
    value = 0.0f; /* the game leaves it unset, which shows only for a shape it does not know */
#endif
    if (power == 0.0f) {
        power = 1.0f;
    }
    for (i = 0; i < half + 1; i++) {
        if (i <= dead_end) {
            value = 0.0f;
        } else if (i >= full_start && full != 0.0f) {
            value = 1.0f;
        } else {
            switch (shape) {
            case SHAPE_LINEAR:
                value = t * power;
                break;
            case SHAPE_SQUARE:
                value = t * t * power;
                break;
            case SHAPE_EXPONENTIAL:
                value = (exponential(t) - 0.5f) / exponential(1.0f) * power;
                break;
            case SHAPE_POWER:
                value = __builtin_fabsf(power_of(t, power));
                break;
            }
            t += step;
        }
        if (value > 1.0f) {
            value = 1.0f;
        } else if (value < 0.0f) {
            value = 0.0f;
        }
        if (half - i >= 0) {
            table[half - i] = -value;
        }
        if (half + i < (s32)count) {
            table[half + i] = value;
        }
    }
    return 1;
}
