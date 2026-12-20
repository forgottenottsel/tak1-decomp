#include "ps2_types.h"

extern s32 av1_s9w14s1_fn_00207848(u8 *self);
extern s32 av1_s9w14s1_fn_00207850(u8 *self);
extern s32 av1_s9w14s1_fn_00207970(u8 *self);
extern s32 av1_s9w14s1_fn_0025f888(u8 *a0, u8 *a1);
extern s32 av1_s9w14s1_fn_0025fef8(u8 *a0, u8 *a1, u8 *a2);
extern u32 av1_s9w14s1_fn_002dcd88(u8 *a0, u8 *a1, u8 *a2);
extern u8 *av1_s9w14s1_fn_0021ca78(s32 a0, s32 a1, s32 a2);
extern u8 *av1_s9w14s1_fn_002be530(u8 *a0, s32 a1, u8 *a2);
extern u8 av1_s9w14s1_g_00422f40[];
extern u8 av1_s9w14s1_g_00423c10[];
extern u8 av1_s9w14s1_g_00423c18[];
extern u8 av1_s9w14s1_g_004442a8[];
extern void av1_s9w14s1_fn_00207998(u8 *self, s32 a1);
extern void av1_s9w14s1_fn_0021f030(u8 *a0, u8 *a1);
extern void av1_s9w14s1_fn_0021f078(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
extern void av1_s9w14s1_fn_00262818(s32 a0, s32 a1, s32 a2, s32 a3, f32 f12, f32 f13, f32 f14, f32 f15);
extern void av1_s9w14s1_fn_00262918(s32 a0, s32 a1, f32 f12, f32 f13);
extern void av1_s9w14s1_fn_002c3920(u8 *a0, s32 a1, u8 *a2, u8 *a3, u8 *a4);
extern void av1_s9w14s1_fn_0032cd78(u8 *a0, u8 *a1, u8 a2, f32 f12);
extern void av1_s9w14s1_fn_0033fcd8(u8 *a0);
extern void av1_s9w14s1_fn_00380e38(void *dst, s32 val, u32 len);

void av1_s9w14s1_001627a0(u8 *arg0, s32 arg1) {
    u8 sp[0x10];
    u8 *temp_s1;
    u8 *temp_v0;

    temp_s1 = *(u8 **)(arg0 + 0xc8);
    av1_s9w14s1_fn_002dcd88(temp_s1, av1_s9w14s1_g_00422f40, sp);
    temp_v0 = av1_s9w14s1_fn_002be530(*(u8 **)(temp_s1 + 0xa4), arg1, av1_s9w14s1_g_00423c10);
    av1_s9w14s1_fn_002c3920(av1_s9w14s1_g_004442a8, 0x1002c, temp_v0, temp_s1, NULL);
    av1_s9w14s1_fn_0032cd78(temp_v0, temp_s1, sp[0], 0.7f);
    av1_s9w14s1_fn_002c3920(av1_s9w14s1_g_004442a8, 0x2002b, NULL, temp_s1, temp_v0 != NULL ? temp_v0 + 0x200 : NULL);
    if (av1_s9w14s1_fn_002be530(*(u8 **)(temp_v0 + 0xa4), 3, av1_s9w14s1_g_00423c18) != NULL) {
        av1_s9w14s1_fn_002c3920(av1_s9w14s1_g_004442a8, 0x800f1, NULL, temp_s1, NULL);
    }
}
void av1_s9w14s1_002078a0(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *s1;
    u8 *s0;
    s32 tmp;

    if (arg2 != 0) {
        *(s32 *)(arg1 + 0) = av1_s9w14s1_fn_00207970(arg0);
        *(f32 *)(arg1 + 4) = *(f32 *)(arg0 + 0x280);
        *(f32 *)(arg1 + 8) = *(f32 *)(arg0 + 0x284);
        *(f32 *)(arg1 + 0xc) = *(f32 *)(arg0 + 0x288);
    } else {
        av1_s9w14s1_fn_00207998(arg0, *(s32 *)(arg1 + 0));
        *(f32 *)(arg0 + 0x280) = *(f32 *)(arg1 + 4);
        *(f32 *)(arg0 + 0x284) = *(f32 *)(arg1 + 8);
        *(f32 *)(arg0 + 0x288) = *(f32 *)(arg1 + 0xc);
    }
    s1 = *(u8 **)(arg0 + 8);
    s0 = *(u8 **)(s1 + 4);
    s1 += *(s16 *)(s0 + 0xd0);
    s0 += 0xd0;
    tmp = av1_s9w14s1_fn_00207848(arg0);
    (*(void (**)(u8 *, u8 *, s32))(s0 + 4))(s1, arg1 + tmp, arg2);
    av1_s9w14s1_fn_00207850(arg0);
}
s32 av1_s9w14s1_0025fda0(u8 *arg0, s32 arg1, u8 *arg2) {
    u8 sp[0x40];
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 6; i++) {
        u8 *p = arg2 + 0x1e0 + i * 0xf0;
        if (av1_s9w14s1_fn_0025fef8(arg0, p, sp) != 0) {
            s32 a = av1_s9w14s1_fn_0025f888(arg0, arg2 + 0x270 + i * 0xf0);
            s32 b = av1_s9w14s1_fn_0025f888(arg0, arg2 + 0x298 + i * 0xf0);
            av1_s9w14s1_fn_00262818(arg1, count, a, b, *(f32 *)(p + 0x90), *(f32 *)(p + 0x94), *(f32 *)(p + 0xb8), *(f32 *)(p + 0xbc));
            av1_s9w14s1_fn_00262918(arg1, count, *(f32 *)(p + 0xe0), *(f32 *)(p + 0xe4));
            count++;
        }
    }
    return 1;
}
extern struct {
    u8 *f00;
    u8 *f04;
    u8 pad08[8];
    u8 f10[0x10];
    s32 f20;
    s8 f24;
    u8 pad25[7];
} av1_s9w14s1_g_004413d8;

void av1_s9w14s1_002abc28(s32 arg0) {
    u8 *temp_s3;
    u8 *var_v0;

    av1_s9w14s1_fn_00380e38(&av1_s9w14s1_g_004413d8, 0, 0x2c);
    temp_s3 = (u8 *)&av1_s9w14s1_g_004413d8.f04;
    av1_s9w14s1_g_004413d8.f20 = arg0;
    av1_s9w14s1_g_004413d8.f00 = av1_s9w14s1_fn_0021ca78(arg0 * 0xd0, 0x10, 0);
    av1_s9w14s1_fn_0021f030(temp_s3, NULL);
    av1_s9w14s1_fn_0021f078(temp_s3, av1_s9w14s1_g_004413d8.f00, av1_s9w14s1_g_004413d8.f20, 0xd0);
    av1_s9w14s1_fn_0021f030(av1_s9w14s1_g_004413d8.f10, NULL);
    var_v0 = av1_s9w14s1_g_004413d8.f04;
    if (var_v0 != NULL) {
        do {
            *(s32 *)(var_v0 + 0xc8) = 0;
            var_v0 = *(u8 **)var_v0;
        } while (var_v0 != NULL);
    }
    av1_s9w14s1_g_004413d8.f24 = 1;
}
void av1_s9w14s1_00338938(u8 *arg0) {
    s32 i;
    u8 *p = arg0 + 0x358;

    for (i = 0; i < 18; i++) {
        u8 *obj0 = *(u8 **)(p - 0xd8);
        u8 *vt0 = *(u8 **)(obj0 + 0x1a0);
        (*(void (**)(u8 *))(vt0 + 0x1b4))(obj0 + *(s16 *)(vt0 + 0x1b0));
        {
            u8 *obj1 = *(u8 **)(p - 0x90);
            u8 *vt1 = *(u8 **)(obj1 + 0x1a0);
            (*(void (**)(u8 *))(vt1 + 0x1b4))(obj1 + *(s16 *)(vt1 + 0x1b0));
        }
        {
            u8 *obj2 = *(u8 **)(p - 0x48);
            u8 *vt2 = *(u8 **)(obj2 + 0x1a0);
            (*(void (**)(u8 *))(vt2 + 0x1b4))(obj2 + *(s16 *)(vt2 + 0x1b0));
        }
        {
            u8 *obj3 = *(u8 **)p;
            u8 *vt3 = *(u8 **)(obj3 + 0x1a0);
            (*(void (**)(u8 *))(vt3 + 0x1b4))(obj3 + *(s16 *)(vt3 + 0x1b0));
        }
        p += 4;
    }
    av1_s9w14s1_fn_0033fcd8(arg0 + 0xd0);
    *(s8 *)(arg0 + 0x464) = 0;
}
