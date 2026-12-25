#include "ps2_types.h"

extern f32 av1_fn_00335750(u8 *self);
extern f32 av1_fn_0033f728(void);
extern f32 av1_fn_0033f760(void);
extern s32 av1_fn_00343d20(u8 *a0, const void *a1);
extern u8 *av1_g_00421f38;
extern u8 av1_g_00421058[];
extern void *av1_fn_00343040(const char *fmt, ...);
extern void av1_fn_00334750(u8 *self, f32 a, f32 b);
extern void av1_fn_00334b58(u8 *obj, s32 enable);
extern void av1_fn_00334bb8(u8 *a0, s32 a1);
extern void av1_fn_00335660(u8 *self, const void *a1, s32 a2, s32 a3, u32 a4);
extern void av1_fn_0033f238(u8 *arg0);
extern void av1_fn_0033f990(u8 *arg0);
extern void av1_fn_00340248(u8 *a0, f32 f0, f32 f1);
extern void av1_fn_003404c8(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_fn_00340f80(u8 *p0);
extern void av1_fn_00340fc8(u8 *self, s8 a1);

void func_00127F50(void *a0) {
    u8 *self = (u8 *)a0;
    u8 *sub = 0;
    s32 pct;

    if (*(s32 *)(av1_g_00421f38 + 0x254) != 0) {
        sub = *(u8 **)(av1_g_00421f38 + 0x24c);
    }
    pct = (s32)((*(f32 *)(sub + 0x298) / *(f32 *)(sub + 0x29c)) * 100.0f);

    if (*(u8 *)(self + 0x77ad9) == 0) {
        u8 *txt = self + 0x293f0;
        f32 sw, tw;
        av1_fn_0033f990(txt);
        av1_fn_00335660(txt, av1_fn_00343040((const char *)av1_g_00421058, pct),
                        *(s32 *)(self + 0x1bc), 0x1c, 0x1c);
        sw = av1_fn_0033f728();
        tw = av1_fn_00335750(txt);
        av1_fn_00340248(txt, sw * 0.5f - tw * 0.5f, av1_fn_0033f760() * 0.05f);
        av1_fn_003404c8(txt, 1.0f, 1.0f, 1.0f, 0.0f);
        av1_fn_00340f80(txt);
        av1_fn_00340fc8(txt, 0);

        av1_fn_0033f238(*(u8 **)(self + 0x29560));

        av1_fn_00334b58(*(u8 **)(self + 0x29560) + 0x304, 1);
        av1_fn_00334750(*(u8 **)(self + 0x29560) + 0x304, 0.0f, 0.1f);
        av1_fn_00334750(*(u8 **)(self + 0x29560) + 0x304, 1.0f, 1.0f);
        av1_fn_00334750(*(u8 **)(self + 0x29560) + 0x304, 4.0f, 1.0f);
        av1_fn_00334750(*(u8 **)(self + 0x29560) + 0x304, 5.0f, 0.0f);
        av1_fn_00334bb8(*(u8 **)(self + 0x29560) + 0x304, 0);

        av1_fn_00334b58(*(u8 **)(self + 0x29560) + 0x64, 1);
        av1_fn_00334750(*(u8 **)(self + 0x29560) + 0x64, 0.0f, av1_fn_0033f760() * -0.2f);
        av1_fn_00334750(*(u8 **)(self + 0x29560) + 0x64, 1.0f, av1_fn_0033f760() * 0.05f);
        av1_fn_00334750(*(u8 **)(self + 0x29560) + 0x64, 4.0f, av1_fn_0033f760() * 0.05f);
        av1_fn_00334750(*(u8 **)(self + 0x29560) + 0x64, 5.0f, av1_fn_0033f760() * -0.2f);
        av1_fn_00334bb8(*(u8 **)(self + 0x29560) + 0x64, 0);
    } else {
        av1_fn_00343d20(self + 0x29760, av1_fn_00343040((const char *)av1_g_00421058, pct));
        av1_fn_00340f80(self + 0x293f0);
    }
}
