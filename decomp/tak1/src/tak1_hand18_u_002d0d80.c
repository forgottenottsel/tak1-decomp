#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define TINY 1e-10f

static __inline__ f32 magnitude(f32 x) {
    f32 r;
    PS2_FPU_ABS_S(r, x);
    return r;
}

/* Size of a correction: relative to the value once that is larger than 1. */
static __inline__ f32 change(f32 delta, f32 value) {
    f32 r;
    if (magnitude(value) > 1.0f) r = magnitude(delta / value);
    else r = magnitude(delta);
    return r;
}

/* Splits a polynomial with coefficients a[0..degree] into quadratic factors x^2 - p x - q (Bairstow's method), starting from the
 * given first_p and first_q. Writes the p, q pairs to factors; b needs room for 2 * (degree + 1) values, and a is overwritten.
 * Returns the true degree, -1 if a factor does not converge, or -2 if the polynomial is zero. */
s32 func_002D0D80(s32 degree, f32 *a, f32 *factors, f32 *b, s32 max_steps, f32 first_p, f32 first_q, f32 p_error, f32 q_error) {
    f32 p, q;
    f32 *c;
    s32 left, zeros, count, step, i;

    while (1) {
        if (degree <= 0) return -2;
        if (magnitude(a[degree]) > TINY) break;
        degree--;
    }
    left = degree;
    zeros = 0;
    while (magnitude(a[0]) <= TINY) {
        zeros++;
        for (i = 0; i < left; i++) a[i] = a[i + 1];
        left--;
    }
    c = b + left + 1;
    count = 0;
    p = first_p;
    q = first_q;
    while (left > 2) {
        for (step = 0; step < max_steps; step++) {
            f32 det;
            b[left] = a[left];
            i = left - 1;
            b[i] = a[i] + p * b[left];
            c[left] = b[left];
            c[i] = b[i] + p * c[left];
            for (i = left - 2; i >= 0; i--) {
                b[i] = a[i] + p * b[i + 1] + q * b[i + 2];
                c[i] = b[i] + p * c[i + 1] + q * c[i + 2];
            }
            det = c[2] * c[2] - c[3] * c[1];
            if (magnitude(det) > TINY) {
                f32 dp = (b[0] * c[3] - b[1] * c[2]) / det;
                f32 dq = (b[1] * c[1] - b[0] * c[2]) / det;
                p += dp;
                q += dq;
                if (change(dp, p) < p_error && change(dq, q) < q_error) break;
            } else {
                p += 1.0f;
                q += 1.0f;
                step = -1;
            }
        }
        if (step >= max_steps) return -1;
        factors[count++] = p;
        factors[count++] = q;
        left -= 2;
        for (i = 0; i <= left; i++) a[i] = b[i + 2];
    }
    switch (left) {
    case 1:
        factors[count++] = -a[0] / a[1];
        factors[count++] = 0.0f;
        zeros--;
        break;
    case 2:
        factors[count++] = -a[1] / a[2];
        factors[count++] = -a[0] / a[2];
        break;
    }
    while (zeros > 0) {
        factors[count++] = 0.0f;
        factors[count++] = 0.0f;
        zeros -= 2;
    }
    return degree;
}
