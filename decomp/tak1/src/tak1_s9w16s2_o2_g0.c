#include "ps2_types.h"

extern u8 av1_s9w16s2_g_0041e8a9[];
extern u8 av1_s9w16s2_g_004262f0[];
extern void av1_s9w16s2_fn_001be1d8(u8 *a0, u8 *a1, s32 a2, s32 a3);

void av1_s9w16s2_001d53f8(u8 *a0) {
    f32 arr[6];
    u8 *p;
    u8 *obj;
    u8 *vt;

    *(u8 *)(a0 + 0xd8) = 1;
    av1_s9w16s2_fn_001be1d8(*(u8 **)a0, av1_s9w16s2_g_004262f0, 1, 0);
    p = *(u8 **)a0;
    *(f32 *)(a0 + 0xd4) = *(f32 *)(a0 + 0xe0);
    obj = *(u8 **)(p + 0x420);
    vt = *(u8 **)(obj + 4);
    (*(void (**)(u8 *, f32 *))(vt + 0x14))(obj + *(s16 *)(vt + 0x10), arr);
    if (arr[2] - arr[1] < 1.0f) {
        *(f32 *)(a0 + 0xd0) = 0.0f;
    } else {
        f32 v = *(f32 *)(a0 + 0xd0) + *(f32 *)(a0 + 0xe4);
        *(f32 *)(a0 + 0xd0) = v;
        if (v > *(f32 *)(a0 + 0xe8)) {
            *(f32 *)(a0 + 0xd0) = *(f32 *)(a0 + 0xe8);
        }
    }
}
s32 av1_s9w16s2_00385298(const s8 *s1, const s8 *s2) {
    while (*s1 != 0) {
        s32 c1 = *s1;
        s32 c2 = *s2;
        s32 l1 = (av1_s9w16s2_g_0041e8a9[c1] & 1) ? (c1 + 0x20) : c1;
        s32 l2 = (av1_s9w16s2_g_0041e8a9[c2] & 1) ? (c2 + 0x20) : c2;
        if (l1 != l2) {
            break;
        }
        s1++;
        s2++;
    }
    {
        u32 u1 = *(const u8 *)s1;
        u32 u2 = *(const u8 *)s2;
        u32 r1 = (av1_s9w16s2_g_0041e8a9[u1] & 1) ? (u1 + 0x20) : u1;
        u32 r2 = (av1_s9w16s2_g_0041e8a9[u2] & 1) ? (u2 + 0x20) : u2;
        return (s32)(r1 - r2);
    }
}
