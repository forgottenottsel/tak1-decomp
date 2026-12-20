#include "ps2_types.h"

extern void av1_s9w6s1_fn_002c2da0(u8 *a0, u8 *a1);

struct Av1Copy92 {
    u32 w[23];
};

u8 *av1_s9w6s1_002c2a50(u8 *arg0, u8 *arg1) {
    s32 i;
    s32 j;
    f32 *dst_f;
    f32 *src_f;
    s32 *d1;
    s32 *s1;
    s32 *d2;
    s32 *s2;
    f32 *d3;
    f32 *s3;

    *(s32 *)(arg0 + 0) = *(s32 *)(arg1 + 0);
    *(s32 *)(arg0 + 4) = *(s32 *)(arg1 + 4);
    *(s32 *)(arg0 + 8) = *(s32 *)(arg1 + 8);
    av1_s9w6s1_fn_002c2da0(arg0 + 0x10, arg1 + 0x10);
    src_f = (f32 *)(arg1 + 0x880);
    dst_f = (f32 *)(arg0 + 0x880);
    dst_f[0] = src_f[0];
    dst_f[1] = src_f[1];
    dst_f[2] = src_f[2];
    dst_f[3] = src_f[3];
    dst_f[4] = src_f[4];
    dst_f[5] = src_f[5];
    dst_f[6] = src_f[6];
    dst_f[7] = src_f[7];
    dst_f[8] = src_f[8];
    dst_f[9] = src_f[9];
    dst_f[10] = src_f[10];
    dst_f[11] = src_f[11];
    dst_f[12] = src_f[12];
    dst_f[13] = src_f[13];
    dst_f[14] = src_f[14];
    dst_f[15] = src_f[15];
    *(OpenTakVec4 *)(arg0 + 0x8C0) = *(OpenTakVec4 *)(arg1 + 0x8C0);
    *(s32 *)(arg0 + 0x8D0) = *(s32 *)(arg1 + 0x8D0);
    *(s32 *)(arg0 + 0x8D4) = *(s32 *)(arg1 + 0x8D4);
    *(s32 *)(arg0 + 0x8D8) = *(s32 *)(arg1 + 0x8D8);
    d1 = (s32 *)(arg0 + 0x8DC);
    i = 3;
    s1 = (s32 *)(arg1 + 0x8DC);
    do {
        *d1++ = *s1++;
        i--;
    } while (i != -1);
    d2 = (s32 *)(arg0 + 0x8EC);
    i = 3;
    s2 = (s32 *)(arg1 + 0x8EC);
    do {
        *d2++ = *s2++;
        i--;
    } while (i != -1);
    d3 = (f32 *)(arg0 + 0x8FC);
    s3 = (f32 *)(arg1 + 0x8FC);
    j = 3;
    do {
        *d3++ = *s3++;
        j--;
    } while (j != -1);
    *(s32 *)(arg0 + 0x90C) = *(s32 *)(arg1 + 0x90C);
    *(u16 *)(arg0 + 0x910) = *(u16 *)(arg1 + 0x910);
    *(u8 *)(arg0 + 0x912) = *(u8 *)(arg1 + 0x912);
    *(u8 *)(arg0 + 0x913) = *(u8 *)(arg1 + 0x913);
    *(struct Av1Copy92 *)(arg0 + 0x914) = *(struct Av1Copy92 *)(arg1 + 0x914);
    return arg0;
}
