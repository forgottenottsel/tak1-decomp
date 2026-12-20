#include "ps2_vu0_mmi.h"

extern u8 *av1_s9w15s3_fn_003543e0(u8 *a0, u8 *a1);
extern u8 *av1_s9w15s3_fn_00354400(u8 *a0, u8 *a1, u8 *a2);
extern void av1_s9w15s3_fn_00350a48(u8 *a0);
extern void av1_s9w15s3_fn_00352b58(u8 *a0);

void av1_s9w15s3_00350238(u8 *a0) {
    u8 *p;

    p = av1_s9w15s3_fn_003543e0(*(u8 **)(a0 + 0x24), a0);
    while (p != NULL) {
        av1_s9w15s3_fn_00352b58(p);
        p = av1_s9w15s3_fn_00354400(*(u8 **)(a0 + 0x24), a0, p);
    }
    *(s32 *)(a0 + 0xc0) = 0;
    if (*(s32 *)(a0 + 0x70) == 1) {
        f32 *dst;
        f32 *src;
        *(s32 *)(a0 + 0x70) = 2;
        src = *(f32 **)(a0 + 0x98);
        dst = (f32 *)(a0 + 0x74);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
        dst[8] = src[8];
        PS2_COPY_QWORD(a0 + 0xa0, *(u8 **)(a0 + 0xb0));
    }
    av1_s9w15s3_fn_00350a48(a0);
}
