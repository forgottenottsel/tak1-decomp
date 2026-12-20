#include "ps2_types.h"

extern s32 av1_s9w3s3_fn_003696e0(void *a0, s32 a1);
extern s32 av1_s9w3s3_g_0042d000;
extern s32 av1_s9w3s3_g_0042d004;
extern s32 av1_s9w3s3_g_0042d00c;
extern u32 av1_s9w3s3_g_0042cffc;
extern u32 av1_s9w3s3_g_0042d008;

s32 av1_s9w3s3_00369520(void *arg0) {
    s32 avail;
    s32 qwc;
    u32 end;
    u32 next;

    avail = av1_s9w3s3_g_0042d004 - av1_s9w3s3_g_0042d00c;
    av1_s9w3s3_g_0042d008 = (u32)av1_s9w3s3_g_0042d00c;
    while (1) {
        if (avail < 0) {
            avail += av1_s9w3s3_g_0042d000;
        }
        if (avail >= 0x1000) {
            break;
        }
        if (av1_s9w3s3_fn_003696e0(arg0, 1) == 0) {
            avail += 0xF;
            break;
        }
        avail = av1_s9w3s3_g_0042d004 - av1_s9w3s3_g_0042d00c;
    }
    qwc = avail & ~0xF;
    if (qwc > 0x1000) {
        qwc = 0x1000;
    }
    end = av1_s9w3s3_g_0042cffc + (u32)av1_s9w3s3_g_0042d000;
    if (end < av1_s9w3s3_g_0042d008 + (u32)qwc) {
        qwc = (s32)(end - av1_s9w3s3_g_0042d008);
    }
    next = av1_s9w3s3_g_0042d008 + (u32)qwc;
    *(volatile s32 *)0x1000B420 = qwc / 16;
    *(volatile u32 *)0x1000B410 = av1_s9w3s3_g_0042d008;
    *(volatile s32 *)0x1000B400 = 0x101;
    av1_s9w3s3_g_0042d00c = (s32)next;
    if (next >= end) {
        av1_s9w3s3_g_0042d00c = (s32)(next - (u32)av1_s9w3s3_g_0042d000);
    }
    return 1;
}
