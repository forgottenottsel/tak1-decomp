#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

/* Start of row i in a packed upper-triangular n x n matrix, offset so that adding the column gives the element. */
#define PACKED_ROW(i, n) (((i) * (2 * (n) - (i) - 1)) >> 1)

/* Solves (U^T)(D U) x = b in place, with the factors packed as an upper triangle: forward, then back substitution. */
void func_002D1DB0(const f32 *factor, f32 *x, s32 n) {
    s32 i, j;
    f32 sum;

    for (i = 1; i < n; i++) {
        sum = x[0] * factor[i];
        for (j = 1; j < i; j++) {
            sum += x[j] * factor[PACKED_ROW(j, n) + i];
        }
        x[i] -= sum;
    }
    for (i = n - 1; i >= 0; i--) {
        s32 row = PACKED_ROW(i, n);

        sum = 0.0f;
        for (j = i + 1; j < n; j++) {
            sum += factor[row + j] * x[j];
        }
        x[i] = x[i] / factor[row + i] - sum;
    }
}
