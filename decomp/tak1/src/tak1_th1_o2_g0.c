#include "ps2_types.h"

extern s32 av1_fn_002d0d80(s32 a0, s32 a1, f32 *a2);
extern s32 av1_fn_002d1188(f32 *a0, f32 *a1, s32 a2, f32 f12, f32 f13);

s32 av1_th1_002d1308(s32 a0, s32 a1, f32 *a2) {
    s32 n = av1_fn_002d0d80(a0, a1, a2);
    s32 i;
    s32 out;
    s32 odd;

    if (n < 0) {
        return n;
    }
    i = 0;
    out = 0;
    for (; i < n; i += 2) {
        if (av1_fn_002d1188(&a2[out], &a2[out + 1], 0, a2[i], a2[i + 1]) != 0) {
            out += 2;
        }
    }
    odd = n & 1;
    if ((u8)odd != 0) {
        return out - 1;
    }
    return out;
}
