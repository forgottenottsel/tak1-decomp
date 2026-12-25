#include "ps2_types.h"

extern s32 av1_fn_001c19a0(void *self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);
extern s32 av1_fn_0034c6d8(void *self, const char *s);
extern s32 av1_fn_0034c7a0(void *self, const char *s);
extern s32 av1_fn_0035d9e8(void *a0);
extern s32 av1_fn_0035ef20(void *a0, void *a1);
extern u8 av1_g_00441380[];
extern void *av1_fn_0021ca78(u32 a0, u32 a1, s32 a2);
extern void *av1_fn_0034c868(void *self, void *e);
extern void av1_fn_001b9458(void *p, void *v);
extern void av1_fn_0021f030(void *a0, void *a1);
extern void av1_fn_0021f078(void *arg0, void *arg1, u32 arg2, u32 arg3);
extern void av1_fn_002c1858(void *a0, f32 f0);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

void func_00208E58(u8 *a0) {
    u8 *p = *(u8 **)(*(u8 **)(a0 + 8) + 0xc);
    if (((u8)(*(u64 *)(p + 0x5c4) & 0xffffffffu)) & 1) {
        av1_fn_001c19a0(*(void **)a0, 0x2701, 0, 0, 0, 1);
    } else {
        av1_fn_001c19a0(*(void **)a0, 0x2700, 0, 0, 0, 1);
    }
    av1_fn_002c1858(*(u8 **)(*(u8 **)a0 + 0xa4) + 0x108, 1.0f);
    av1_fn_001b9458(*(void **)a0, a0 + 0xc);
    a0[0xc0] = 0;
}
u32 func_002A0F70(s32 a0) {
    av1_fn_00380e38(av1_g_00441380, 0, 0x20);
    if (a0 == 0) {
        return 1;
    }
    *(s32 *)(av1_g_00441380 + 0) = a0;
    *(void **)(av1_g_00441380 + 4) = av1_fn_0021ca78((u32)a0 * 0x3f0, 0x10, 0);
    av1_fn_0021f030(av1_g_00441380 + 8, (void *)0);
    av1_fn_0021f078(av1_g_00441380 + 8, *(void **)(av1_g_00441380 + 4), *(u32 *)(av1_g_00441380 + 0), 0x3f0);
    av1_fn_0021f030(av1_g_00441380 + 0x14, (void *)0);
    return 1;
}
void *func_0034C9D0(u8 *a0, const char *a1) {
    s32 idx1;
    s32 idx2;
    if (*(void **)(a0 + 8) == (void *)0) {
        return (void *)0;
    }
    idx1 = av1_fn_0034c6d8(a0, a1);
    if (idx1 >= 0) {
        return av1_fn_0034c868(a0, *(u8 **)(*(u8 **)(a0 + 8) + 0x1c) + idx1 * 0x14);
    }
    idx2 = av1_fn_0034c7a0(a0, a1);
    if (idx2 >= 0) {
        return *(u8 **)(*(u8 **)(a0 + 8) + 0x18) + idx2 * 0x14;
    }
    return (void *)0;
}
s32 func_0035A4E0(u8 *a0) {
    u8 buf[0x50];
    if (a0[0x5d] == 0) {
        return 1;
    } else {
        u8 f11;
        s32 r;
        s32 ret;
        av1_fn_0035ef20(*(void **)(a0 + 0x20), buf);
        a0[0x6c] = (buf[0x12] != 0);
        f11 = (buf[0x11] != 0);
        r = (av1_fn_0035d9e8(*(void **)(a0 + 0x28)) != 0);
        *(s32 *)(a0 + 0x70) = *(s32 *)(buf + 0x34);
        ret = 0;
        if (a0[0x5c] != 0 || f11 != 0 || r != 0 || *(s32 *)(buf + 0x34) < *(s32 *)(a0 + 0x18)) {
            ret = 1;
        }
        return ret;
    }
}
