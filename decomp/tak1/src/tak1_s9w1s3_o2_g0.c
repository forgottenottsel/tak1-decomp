#include "ps2_types.h"

extern const char av1_s9w1s3_g_0042b9f0[];
extern const char av1_s9w1s3_g_0042ba00[];
extern const char av1_s9w1s3_g_0042ba08[];
extern const char av1_s9w1s3_g_0042ba18[];
extern const char av1_s9w1s3_g_0042ba28[];
extern const char av1_s9w1s3_g_0042ba38[];
extern const char av1_s9w1s3_g_0042ba48[];
extern const char av1_s9w1s3_g_0042ba58[];
extern const char av1_s9w1s3_g_0042ba60[];
extern const char av1_s9w1s3_g_0042ba68[];
extern const char av1_s9w1s3_g_0042ba70[];
extern const char av1_s9w1s3_g_0042ba80[];
extern const char av1_s9w1s3_g_0042ba88[];
extern const char av1_s9w1s3_g_0042ba98[];
extern const char av1_s9w1s3_g_0042baa0[];
extern const char av1_s9w1s3_g_0042baa8[];
extern const char av1_s9w1s3_g_0042bab0[];
extern const char av1_s9w1s3_g_0042bac0[];
extern const char av1_s9w1s3_g_0042bac8[];
extern const char av1_s9w1s3_g_0042bad0[];
extern const char av1_s9w1s3_g_0042bae0[];
extern const char av1_s9w1s3_g_0042baf0[];
extern f32 av1_fn_00362d48(const f32 *p0);
extern f32 av1_s9w1s3_fn_00362d48(const f32 *p0);
extern s32 av1_fn_00362d08(const u32 *self);
extern s32 av1_fn_00381438(const char *s);
extern s32 av1_s9w1s3_fn_00362d08(const u32 *self);
extern s32 av1_s9w1s3_fn_00381438(const char *s);
extern s32 av1_s9w1s3_fn_00385298(const char *s1, const char *s2);
extern u32 av1_fn_00362b08(u8 *self, u32 a1);
extern u32 av1_s9w1s3_fn_00362b08(u8 *self, u32 a1);
extern u8 av1_g_0042b9f0[];
extern u8 av1_g_0042ba00[];
extern u8 av1_g_0042ba08[];
extern u8 av1_g_0042ba18[];
extern u8 av1_g_0042ba28[];
extern u8 av1_g_0042ba38[];
extern u8 av1_g_0042ba48[];
extern u8 av1_g_0042ba58[];
extern u8 av1_g_0042ba60[];
extern u8 av1_g_0042ba68[];
extern u8 av1_g_0042ba70[];
extern u8 av1_g_0042ba80[];
extern u8 av1_g_0042ba88[];
extern u8 av1_g_0042ba98[];
extern u8 av1_g_0042baa0[];
extern u8 av1_g_0042baa8[];
extern u8 av1_g_0042bab0[];
extern u8 av1_g_0042bac0[];
extern u8 av1_g_0042bac8[];
extern u8 av1_g_0042bad0[];
extern u8 av1_g_0042bae0[];
extern u8 av1_g_0042baf0[];
extern void av1_fn_00334750(s32 a0, f32 f12);
extern void av1_fn_00334980(u8 *self);
extern void av1_fn_00334b58(u8 *obj, s32 enable);
extern void av1_fn_00334bb8(u8 *a0, s32 a1);
extern void av1_fn_00362738(s32 a0);
extern void av1_fn_00362918(s32 a0, s32 a1, f32 f12);
extern void av1_fn_00362bd0(u8 *self);
extern void av1_fn_00362ca0(s32 a0, s32 a1);
extern void av1_fn_00385298(s32 a0, s32 a1);
extern void av1_s9w1s3_fn_00334750(u8 *a0, f32 f12, f32 f13);
extern void av1_s9w1s3_fn_00334980(u8 *self);
extern void av1_s9w1s3_fn_00334b58(u8 *obj, s32 enable);
extern void av1_s9w1s3_fn_00334bb8(u8 *a0, s32 a1);
extern void av1_s9w1s3_fn_00362738(u8 *a0, u32 a1, f32 f12);
extern void av1_s9w1s3_fn_00362918(u8 *a0, u32 a1, f32 f12);
extern void av1_s9w1s3_fn_00362bd0(u8 *self);
extern void av1_s9w1s3_fn_00362ca0(u8 *a0, u8 *a1);

u8 * av1_s9w1s3_0030baa0(u8 **arg0) {
    u8 *temp_s0;
    u8 *var_v0;

    temp_s0 = *arg0;
    var_v0 = NULL;
    if (temp_s0 != NULL) {
        if (*(s32 *)temp_s0 == 0) {
            *arg0 = temp_s0 + 4;
            return NULL;
        }
        var_v0 = temp_s0;
        *arg0 += (av1_s9w1s3_fn_00381438((const char *)temp_s0) + 4) & 0xFFFFFFFC;
        return var_v0;
    }
    return var_v0;
}
void av1_s9w1s3_00340bc0(u8 *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3, f32 fparg4) {
    u8 *temp_v0;

    if (*(u8 **)(arg0 + 0x170) == NULL) {
        temp_v0 = *(u8 **)(arg0 + 0x1A0);
        (*(void (**)(u8 *, s32))(temp_v0 + 0x1C4))(arg0 + *(s16 *)(temp_v0 + 0x1C0), 0);
    }
    av1_s9w1s3_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x334);
    av1_s9w1s3_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x334, 0.0f, *(f32 *)(arg0 + 0x64));
    av1_s9w1s3_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x334, fparg0, fparg1);
    av1_s9w1s3_fn_00334b58(*(u8 **)(arg0 + 0x170) + 0x334, 1);
    av1_s9w1s3_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x334, 0);

    av1_s9w1s3_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x364);
    av1_s9w1s3_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x364, 0.0f, *(f32 *)(arg0 + 0x68));
    av1_s9w1s3_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x364, fparg0, fparg2);
    av1_s9w1s3_fn_00334b58(*(u8 **)(arg0 + 0x170) + 0x364, 1);
    av1_s9w1s3_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x364, 0);

    av1_s9w1s3_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x394);
    av1_s9w1s3_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x394, 0.0f, *(f32 *)(arg0 + 0x6C));
    av1_s9w1s3_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x394, fparg0, fparg3);
    av1_s9w1s3_fn_00334b58(*(u8 **)(arg0 + 0x170) + 0x394, 1);
    av1_s9w1s3_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x394, 0);

    av1_s9w1s3_fn_00334980(*(u8 **)(arg0 + 0x170) + 0x304);
    av1_s9w1s3_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, 0.0f, *(f32 *)(arg0 + 0x60));
    av1_s9w1s3_fn_00334750(*(u8 **)(arg0 + 0x170) + 0x304, fparg0, fparg4);
    av1_s9w1s3_fn_00334b58(*(u8 **)(arg0 + 0x170) + 0x304, 1);
    av1_s9w1s3_fn_00334bb8(*(u8 **)(arg0 + 0x170) + 0x304, 0);
}
s32 av1_s9w1s3_0034d6e8(const char *arg0) {
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042b9f0, arg0) == 0) {
        return 2;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba00, arg0) == 0) {
        return 3;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba08, arg0) == 0) {
        return 4;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba18, arg0) == 0) {
        return 5;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba28, arg0) == 0) {
        return 6;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba38, arg0) == 0) {
        return 7;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba48, arg0) == 0) {
        return 8;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba58, arg0) == 0) {
        return 9;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba60, arg0) == 0) {
        return 0xA;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba68, arg0) == 0) {
        return 0xB;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba70, arg0) == 0) {
        return 0xC;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba80, arg0) == 0) {
        return 0xD;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba88, arg0) == 0) {
        return 0xE;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042ba98, arg0) == 0) {
        return 0xF;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042baa0, arg0) == 0) {
        return 0x10;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042baa8, arg0) == 0) {
        return 0x11;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042bab0, arg0) == 0) {
        return 0x12;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042bac0, arg0) == 0) {
        return 0x13;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042bac8, arg0) == 0) {
        return 0x14;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042bad0, arg0) == 0) {
        return 0x15;
    }
    if (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042bae0, arg0) != 0) {
        return (av1_s9w1s3_fn_00385298(av1_s9w1s3_g_0042baf0, arg0) != 0) ? 0 : 0x17;
    }
    return 0x16;
}
void av1_s9w1s3_00362a60(u8 *arg0, u32 arg1) {
    u8 *temp_s0;
    u8 *temp_s2;

    temp_s0 = arg0 + 0x70;
    temp_s2 = arg0 + 0x38;
    av1_s9w1s3_fn_00362ca0(temp_s2, temp_s0);
    av1_s9w1s3_fn_00362bd0(temp_s0);
    if (av1_s9w1s3_fn_00362d08((const u32 *)temp_s2) != 0) {
        *(u32 *)(arg0 + 0xA8) = av1_s9w1s3_fn_00362b08(arg0, arg1);
        *(s32 *)(arg0 + 0xC) = 2;
        return;
    }
    av1_s9w1s3_fn_00362738(arg0, arg1, 0.0f);
    av1_s9w1s3_fn_00362918(arg0, arg1, av1_s9w1s3_fn_00362d48((const f32 *)temp_s2));
    *(u32 *)(arg0 + 0xA8) = 0;
}
