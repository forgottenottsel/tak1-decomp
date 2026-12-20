#include "ps2_types.h"

extern s32 av1_s9w15s2_fn_001be198(u8 *a0);
extern s32 av1_s9w15s2_fn_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern s32 av1_s9w15s2_fn_002be8c8(void *a0, s32 a1);
extern s32 av1_s9w15s2_fn_00343d20(u8 *a0, s32 a1);
extern u8 *av1_s9w15s2_fn_0033b540(void *a0, s32 a1);
extern u8 av1_s9w15s2_g_00426390[];
extern u8 av1_s9w15s2_g_00441360[];
extern u8 av1_s9w15s2_g_004442a8[];
extern void *av1_s9w15s2_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern void *av1_s9w15s2_fn_0021d158(s32 a0);
extern void av1_s9w15s2_fn_001be1d8(void *a0, u8 *a1, s32 a2, s32 a3);
extern void av1_s9w15s2_fn_0021f030(void *a0, s32 a1);
extern void av1_s9w15s2_fn_0021f078(u8 *arg0, void *arg1, s32 arg2, s32 arg3);
extern void av1_s9w15s2_fn_002c3920(u8 *a0, s32 a1, void *a2, void *a3, s32 t0);
extern void av1_s9w15s2_fn_002c3a80(u8 *obj, s32 a1, s32 a2, void *a3, void *t0);
extern void av1_s9w15s2_fn_00339670(u8 *self, u8 *child);
extern void av1_s9w15s2_fn_0033f5a8(u8 *a0, u8 *a1);
extern void av1_s9w15s2_fn_003402e0(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w15s2_fn_00340fc8(u8 *self, s8 a1);
extern void av1_s9w15s2_fn_00380e38(void *dst, s32 val, u32 len);

void av1_s9w15s2_001d6050(u8 *a0) {
    s16 s;

    s = (s16)av1_s9w15s2_fn_002be8c8(*(void **)(*(u8 **)a0 + 0xa4), 1);
    if (s == 0x100) {
        av1_s9w15s2_fn_001c19a0(*(void **)a0, 0x400, 1, 1, 1, 1);
        av1_s9w15s2_fn_002c3a80(av1_s9w15s2_g_004442a8, 0x200a1, 0, a0, *(void **)(*(u8 **)(a0 + 0x9c) + 0x380));
        *(s32 *)(a0 + 0x144) = 3;
        av1_s9w15s2_fn_001be1d8(*(void **)a0, av1_s9w15s2_g_00426390, 1, 1);
    }
}
void av1_s9w15s2_001fa6d0(u8 *a0) {
    u32 sp0[4];

    if (av1_s9w15s2_fn_001be198(*(u8 **)a0) != 0) {
        u8 *a2 = *(u8 **)(*(u8 **)a0 + 0x4494);
        u8 *vt = *(u8 **)(a2 + 0x30);
        ((void (*)(void *, s32))(size_t)(*(u32 *)(vt + 0x64)))(a2 + *(s16 *)(vt + 0x60), 0);
        *(s32 *)(*(u8 **)a0 + 0x4494) = 0;
    } else {
        sp0[0] = *(u32 *)(*(u8 **)a0 + 0x4494);
        av1_s9w15s2_fn_002c3920(av1_s9w15s2_g_004442a8, 0x20006, sp0, *(u8 **)a0, 0);
        {
            u8 *a2 = *(u8 **)(*(u8 **)a0 + 0x4494);
            u8 *vt = *(u8 **)(a2 + 0x30);
            ((void (*)(void *, s32))(size_t)(*(u32 *)(vt + 0x64)))(a2 + *(s16 *)(vt + 0x60), 1);
        }
    }
}
s32 av1_s9w15s2_002a0d48(s32 a0) {
    s32 i;
    u8 *p;

    av1_s9w15s2_fn_00380e38(av1_s9w15s2_g_00441360, 0, 0x20);
    if (a0 == 0) {
        return 1;
    }
    *(s32 *)av1_s9w15s2_g_00441360 = a0;
    *(void **)(av1_s9w15s2_g_00441360 + 4) = av1_s9w15s2_fn_0021ca78(a0 * 0x50, 0x10, 0);
    av1_s9w15s2_fn_0021f030(av1_s9w15s2_g_00441360 + 8, 4);
    av1_s9w15s2_fn_0021f078(av1_s9w15s2_g_00441360 + 8, *(void **)(av1_s9w15s2_g_00441360 + 4), *(s32 *)av1_s9w15s2_g_00441360, 0x50);
    av1_s9w15s2_fn_0021f030(av1_s9w15s2_g_00441360 + 0x14, 4);
    i = 0;
    p = *(u8 **)(av1_s9w15s2_g_00441360 + 4);
    if (*(s32 *)av1_s9w15s2_g_00441360 > 0) {
        do {
            p[0] = 7;
            i++;
            p[1] = 0;
            p += 0x50;
        } while (i < *(s32 *)av1_s9w15s2_g_00441360);
    }
    return 1;
}
void av1_s9w15s2_0033bc00(u8 *a0, s32 a1, s32 a2) {
    void *v0;
    u8 *s1;
    u8 *s0;

    v0 = av1_s9w15s2_fn_0021d158(0x3d0);
    s1 = av1_s9w15s2_fn_0033b540(v0, a2);
    if (s1 != 0) {
        s0 = s1 + 0x20;
        av1_s9w15s2_fn_00340fc8(s0, 0);
        av1_s9w15s2_fn_00343d20(s0, a1);
        av1_s9w15s2_fn_003402e0(s0, 0.5f, 0.5f);
        av1_s9w15s2_fn_0033f5a8(a0 + 0x1c0, s0);
    }
    av1_s9w15s2_fn_00339670(a0 + 0xb2b0, s1);
}
