/* Polynomial solver: the quadratic step. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ f32 square_root(f32 x) {
    f32 root;
    PS2_FPU_SQRT_S(root, x);
    return root;
}

static __inline__ f32 magnitude(f32 x) {
    f32 result;
    PS2_FPU_ABS_S(result, x);
    return result;
}

/* Solves x * x = b * x + c. Returns 1 and both roots when they are real; otherwise returns 0 and, if asked for,
   the real and imaginary parts of the complex pair. */
s32 func_002D1188(f32 *first, f32 *second, s32 want_complex, f32 b, f32 c) {
    f32 discriminant;

    if (magnitude(c) < 1e-10f) {
        *first = b;
        *second = 0.0f;
        return 1;
    }
    discriminant = b * b + c * 4.0f;
    if (discriminant < 0.0f) {
        if (want_complex) {
            *first = b * 0.5f;
            *second = square_root(-discriminant) * 0.5f;
        }
        return 0;
    }
    *second = square_root(discriminant);
    *first = (b + *second) * 0.5f;
    *second = (b - *second) * 0.5f;
    return 1;
}
