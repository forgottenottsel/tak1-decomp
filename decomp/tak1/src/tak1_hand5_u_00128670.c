#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_0042a8f8;
extern s32 av1_gp_00421628;
extern u8 av1_fn_0033b3e0(s32 p0);
extern s32 av1_g_0043f9dc[];
extern void av1_fn_0033f838(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern f32 av1_fn_0033f728(void);
extern f32 av1_fn_0033f760(void);
extern void av1_fn_00340348(s32 self, f32 a, f32 b);
extern u8 av1_g_00421d88[];
extern void av1_fn_0033bc00(s32 a0, const char *a1, s32 a2);
extern void av1_fn_0033c328(s32 self, s32 key);
extern void av1_fn_00340270(s32 self, f32 x, f32 y);
extern s32 av1_fn_0033bfb8(s32 a0, void *a1);
extern u8 av1_g_003f1a60[];
extern s32 av1_fn_0033bfd8(s32 a0, f32 f1, f32 f2, f32 f3, f32 f4);
extern void av1_fn_0033bff8(s32 a0, f32 f1, f32 f2, f32 f3);
extern void av1_fn_0033c050(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern f32 av1_fn_00341120(s32 p0);
extern void av1_fn_00345800(s32 p0, f32 f0);
extern void av1_fn_0033b310(s32 self, void *a1);
extern u8 av1_g_003f1b08[];
extern void av1_fn_0033b358(s32 a0, f32 f1, f32 f2, f32 f3);
extern void av1_fn_0033b3b0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern s32 av1_fn_0033b338(s32 a0, f32 f1, f32 f2, f32 f3, f32 f4);
extern void av1_fn_003404c8(s32 a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_fn_0033aaa8(s32 arg0, s32 arg1, f32 fparg0);
extern void av1_fn_0033a9f0(s32 self, s32 flag);
extern void av1_fn_003403f0(s32 p, s32 v);
extern s32 av1_g_00421f38;
extern void av1_fn_00138a88(s32 a0, s32 a1, u8 a2, u8 a3);
extern u8 av1_g_0012ac70[];
extern void av1_fn_0033c310(s32 a0, void *a1, s32 a2);

void func_00128670(s32 a0) {
    s32 o = av1_g_0042a8f8;
    s32 vt = *(s32 *)PS2_PTR(o + 8);
    s32 r = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(vt + 0x14))(o + *(s16 *)PS2_PTR(vt + 0x10), 0);
    s32 s;
    f32 h, one, q, m4, x;
    if (r != 1) return;
    *(u8 *)PS2_PTR(a0 + 0x77add) = r;
    s = a0 + 0x6c280;
    *(u8 *)PS2_PTR(av1_gp_00421628 + 0xb0) = 0;
    if (av1_fn_0033b3e0(s) != 0) return;
    if (av1_g_0043f9dc[0] == 0) return;
    av1_fn_0033f838(s, *(s32 *)PS2_PTR(a0 + 0x1b0), 9, 0, 1, 1);
    h = 0.5f;
    x = av1_fn_0033f728() * 0.7f;
    one = 1.0f;
    q = 0.75f;
    m4 = -4.0f;
    av1_fn_00340348(s, x, av1_fn_0033f760() * 0.575f);
    av1_fn_0033bc00(s, (const char *)av1_g_00421d88, 0x127);
    av1_fn_0033c328(s, 0x127);
    av1_fn_00340270(s, h, h);
    av1_fn_0033bfb8(s, av1_g_003f1a60);
    av1_fn_0033bfd8(s, one, q, 0.3f, one);
    av1_fn_0033bff8(s, 32.0f, m4, h);
    av1_fn_0033c050(s, 1, 0xff, 2, 2);
    av1_fn_00345800(a0 + 0x72380, av1_fn_00341120(s) * 0.9f);
    av1_fn_0033b310(s, av1_g_003f1b08);
    av1_fn_0033b358(s, 48.0f, m4, h);
    av1_fn_0033b3b0(s, 1, 0xff, 2, 2);
    av1_fn_0033b338(s, 0.82f, 0.48f, 0.14f, one);
    av1_fn_003404c8(s, 0.0f, 0.0f, 0.0f, 0.0f);
    av1_fn_0033aaa8(s, 0, q);
    av1_fn_0033a9f0(s, 1);
    av1_fn_003403f0(s, 0x6000);
    {
        s32 g = av1_g_00421f38;
        *(s32 *)PS2_PTR(s + 0x8000 + 0x333c) = -0x162d;
        av1_fn_00138a88(g, 1, 0, 1);
    }
    av1_fn_0033c310(s, av1_g_0012ac70, a0);
}
