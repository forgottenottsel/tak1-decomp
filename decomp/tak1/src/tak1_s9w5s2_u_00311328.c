#include "ps2_types.h"

extern void av1_s9w5s2_fn_002dcfa8(u8 *self, u8 idx, void *dst);

typedef struct {
    f32 m[9];
} Mat33;

static __inline__ Mat33 mat_mul(Mat33 *a, Mat33 *b) {
    Mat33 r;
    r.m[0] = a->m[0] * b->m[0] + a->m[1] * b->m[3] + a->m[2] * b->m[6];
    r.m[1] = a->m[0] * b->m[1] + a->m[1] * b->m[4] + a->m[2] * b->m[7];
    r.m[2] = a->m[0] * b->m[2] + a->m[1] * b->m[5] + a->m[2] * b->m[8];
    r.m[3] = a->m[3] * b->m[0] + a->m[4] * b->m[3] + a->m[5] * b->m[6];
    r.m[4] = a->m[3] * b->m[1] + a->m[4] * b->m[4] + a->m[5] * b->m[7];
    r.m[5] = a->m[3] * b->m[2] + a->m[4] * b->m[5] + a->m[5] * b->m[8];
    r.m[6] = a->m[6] * b->m[0] + a->m[7] * b->m[3] + a->m[8] * b->m[6];
    r.m[7] = a->m[6] * b->m[1] + a->m[7] * b->m[4] + a->m[8] * b->m[7];
    r.m[8] = a->m[6] * b->m[2] + a->m[7] * b->m[5] + a->m[8] * b->m[8];
    return r;
}

void av1_s9w5s2_00311328(u8 *arg0, void *arg1) {
    Mat33 sp0;
    Mat33 sp30;
    Mat33 *dst;

    av1_s9w5s2_fn_002dcfa8(arg0, *(u8 *)(**(u8 ***)(arg0 + 0x5E0) + 0xDE), &sp0);
    sp30 = mat_mul(&sp0, (Mat33 *)(arg0 + 0x50));
    dst = (Mat33 *)arg1;
    dst->m[0] = sp30.m[0];
    dst->m[1] = sp30.m[1];
    dst->m[2] = sp30.m[2];
    dst->m[3] = sp30.m[3];
    dst->m[4] = sp30.m[4];
    dst->m[5] = sp30.m[5];
    dst->m[6] = sp30.m[6];
    dst->m[7] = sp30.m[7];
    dst->m[8] = sp30.m[8];
}
