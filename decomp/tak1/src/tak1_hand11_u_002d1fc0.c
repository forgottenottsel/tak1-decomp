#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ f32 absf(f32 x) {
    f32 r;
    PS2_FPU_ABS_S(r, x);
    return r;
}

/* Factors an n by n matrix in place into a lower and an upper triangle, for solving linear equations.
 * row[] receives the row order and *swaps the number of swaps; largest[] holds the largest value of each row, which
 * the choice of pivot is scaled by. Returns 0 when a pivot is smaller than `limit`. */
s32 func_002D1FC0(f32 *a, s32 *row, s32 *swaps, f32 *largest, s32 n, f32 limit) {
    s32 i;
    s32 j;
    s32 k;
    s32 at;
    s32 last;
    s32 best_row;
    s32 pivot;
    s32 other;
    f32 best;
    f32 size;

    at = 0;
    for (k = 0; k < n; k++) {
        row[k] = k;
        best_row = at + n;  /* here: the end of the row */
        largest[k] = absf(a[at]);
        for (at++; at < best_row; at++) {
            size = absf(a[at]);
            if (largest[k] < size) {
                largest[k] = size;
            }
        }
    }
    *swaps = 0;
    last = n - 1;
    for (k = 0; k < last; k++) {
        best_row = k;
        pivot = row[k];
        best = absf(a[pivot * n + k] / largest[pivot]);
        for (i = k + 1; i < n; i++) {
            other = row[i];
            size = absf(a[other * n + k] / largest[other]);
            if (best < size) {
                best = size;
                best_row = i;
            }
        }
        if (best < limit) {
            return 0;
        }
        if (best_row != k) {
            pivot = row[best_row];
            row[best_row] = row[k];
            row[k] = pivot;
            (*swaps)++;
        }
        pivot *= n;
        for (i = k + 1; i < n; i++) {
            f32 factor;

            other = row[i] * n;
            factor = a[other + k] / a[pivot + k];
            a[other + k] = factor;
            for (j = k + 1; j < n; j++) {
                a[other + j] -= factor * a[pivot + j];
            }
        }
    }
    pivot = row[last];
    if (absf(a[pivot * n + k] / largest[pivot]) < limit) {
        return 0;
    }
    return 1;
}
