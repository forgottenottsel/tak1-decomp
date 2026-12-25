#include "ps2_types.h"

/* Solves LU x = b for an n x n matrix whose rows are permuted by `perm`. b becomes x; y is scratch. */
void func_002D2278(const f32 *lu, const s32 *perm, f32 *b, f32 *y, s32 n) {
    s32 i;
    s32 j;
    s32 p = perm[0];
    s32 row;
    f32 sum;
    y[p] = b[p];
    for (i = 1; i < n; i++) {
        p = perm[i];
        row = p * n;
        sum = b[p];
        for (j = 0; j < i; j++) sum -= lu[row + j] * y[perm[j]];
        y[p] = sum;
    }
    i = n - 1;
    p = perm[i];
    b[i] = y[p] / lu[p * n + i];
    for (i = n - 2; i >= 0; i--) {
        p = perm[i];
        row = p * n;
        sum = 0.0f;
        for (j = i + 1; j < n; j++) sum += lu[row + j] * b[j];
        b[i] = (y[p] - sum) / lu[row + i];
    }
}
