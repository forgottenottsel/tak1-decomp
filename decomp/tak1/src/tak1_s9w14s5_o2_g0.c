#include "ps2_types.h"

extern s32 av1_s9w14s5_fn_001b9470(u8 *self, s32 a1);
extern s32 av1_s9w14s5_fn_002a8638(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern s32 av1_s9w14s5_fn_002be098(s32 a0, s32 a1);
extern s32 av1_s9w14s5_fn_002be150(s32 a0, s32 a1, u8 *out_is_t4);
extern u8 av1_s9w14s5_g_004247f8[];
extern void av1_s9w14s5_fn_001b9458(u8 *p, u8 *v);
extern void av1_s9w14s5_fn_001c19a0(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s9w14s5_fn_0021d348(void *a0);
extern void av1_s9w14s5_fn_002881e0(u8 *a0, u8 *a1, s32 a2);
extern void av1_s9w14s5_fn_002bdf98(s32 a0, s32 a1, s32 a2);
extern void av1_s9w14s5_fn_002c1858(u8 *a0, f32 f0);
extern void av1_s9w14s5_fn_00334750(u8 *a0, f32 f12, f32 f13);
extern void av1_s9w14s5_fn_00334b78(u8 *p, s32 enable);
extern void av1_s9w14s5_fn_00334bb8(u8 *a0, s32 a1);
extern void av1_s9w14s5_fn_00341938(u8 *self, f32 a, f32 b, f32 c, f32 d);

void av1_s9w14s5_0012ed98(u8 *arg0, f32 f12) {
    if (*(u8 **)(arg0 + 0x6d0) == 0) {
        av1_s9w14s5_fn_00341938(arg0 + 0x560, 0.0f, 1.0f - f12, 1.0f, 1.0f);
    } else {
        f32 f654 = *(f32 *)(arg0 + 0x654);
        av1_s9w14s5_fn_00334750(*(u8 **)(arg0 + 0x6d0) + 0x9f4, 0.0f, f654);
        av1_s9w14s5_fn_00334750(*(u8 **)(arg0 + 0x6d0) + 0x9f4, 0.3f, 1.0f - f12);
        av1_s9w14s5_fn_00334bb8(*(u8 **)(arg0 + 0x6d0) + 0x9f4, 0);
        av1_s9w14s5_fn_00334750(*(u8 **)(arg0 + 0x6d0) + 0xa54, 0.0f, f654);
        av1_s9w14s5_fn_00334750(*(u8 **)(arg0 + 0x6d0) + 0xa54, 0.3f, 1.0f - f12);
        av1_s9w14s5_fn_00334bb8(*(u8 **)(arg0 + 0x6d0) + 0xa54, 0);
    }
}
void av1_s9w14s5_001f86e8(u8 *arg0) {
    av1_s9w14s5_fn_001c19a0(*(u8 **)arg0, 0xc00, 0, 0, 0, 1);
    av1_s9w14s5_fn_002c1858(*(u8 **)(*(u8 **)arg0 + 0xa4) + 0x108, 1.0f);
    av1_s9w14s5_fn_001b9458(*(u8 **)arg0, arg0 + 0x10);
    *(u8 *)(arg0 + 8) =
        (*(u8 *)(*(u8 **)(*(u8 **)(arg0 + 0xc) + 0xac) + 0x6b1) != 0 &&
         av1_s9w14s5_fn_001b9470(*(u8 **)arg0, 0) != 0);
    *(s32 *)(arg0 + 0x108) = 1;
    *(u8 *)(arg0 + 0x104) = 0;
    *(u32 *)(*(u8 **)arg0 + 0x250) &= 0xfffffffb;
    av1_s9w14s5_fn_002881e0(av1_s9w14s5_g_004247f8, *(u8 **)arg0, 0);
}
void av1_s9w14s5_00300fe0(s32 arg0, s32 arg1) {
    u8 flag;
    s32 p;
    s32 res;

    p = av1_s9w14s5_fn_002be098(arg0, arg1) != 0;
    {
        s32 a5 = av1_s9w14s5_fn_002be098(arg0, arg1);
        s32 a4 = av1_s9w14s5_fn_002be098(arg0, arg1) != 0;
        s32 a3 = av1_s9w14s5_fn_002be098(arg0, arg1);
        s32 a2 = av1_s9w14s5_fn_002be098(arg0, arg1);
        s32 a1 = av1_s9w14s5_fn_002be098(arg0, arg1);
        s32 v = av1_s9w14s5_fn_002be150(arg0, arg1, &flag);
        res = av1_s9w14s5_fn_002a8638(v, a1, a2, a3, a4, a5, p, 0, -1);
        av1_s9w14s5_fn_002bdf98(arg0, arg1, res);
        if (flag != 0 && v != 0) {
            av1_s9w14s5_fn_0021d348((void *)(size_t)v);
        }
    }
}
void av1_s9w14s5_0033d270(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0xb2c4);
    f32 *pair;
    if (p == 0) {
        return;
    }
    av1_s9w14s5_fn_00334750(*(u8 **)(p + 0x190) + 0xf4, 0.0f, *(f32 *)(p + 0x54));
    pair = (f32 *)(arg0 + 0xb2ec);
    av1_s9w14s5_fn_00334750(*(u8 **)(p + 0x190) + 0xf4, 0.0f, pair[0]);
    av1_s9w14s5_fn_00334b78(*(u8 **)(p + 0x190) + 0xf4, 1);
    av1_s9w14s5_fn_00334bb8(*(u8 **)(p + 0x190) + 0xf4, 0);
    av1_s9w14s5_fn_00334750(*(u8 **)(p + 0x190) + 0x124, 0.0f, *(f32 *)(p + 0x58));
    av1_s9w14s5_fn_00334750(*(u8 **)(p + 0x190) + 0x124, 0.0f, pair[1]);
    av1_s9w14s5_fn_00334b78(*(u8 **)(p + 0x190) + 0x124, 1);
    av1_s9w14s5_fn_00334bb8(*(u8 **)(p + 0x190) + 0x124, 0);
}
