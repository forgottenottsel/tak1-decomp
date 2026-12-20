#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_00421f38;
extern void av1_fn_00343b40(s32 a0);
extern s32 av1_fn_00343d20(s32 a0, const char *a1);
extern u8 av1_g_003f1a48[];
extern f32 av1_fn_0033f728(void);
extern f32 av1_fn_0033f760(void);
extern void av1_fn_00340248(s32 a0, f32 f0, f32 f1);
extern void av1_fn_003456d0(s32 a0, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void av1_fn_003402e0(s32 a0, f32 f0, f32 f1);
extern void av1_fn_00340f80(s32 a0);
extern void av1_fn_00340fc8(s32 a0, s32 a1);
extern void av1_fn_00334b58(s32 a0, s32 enable);
extern void av1_fn_00334750(s32 a0, f32 a, f32 b);
extern void av1_fn_00334bb8(s32 a0, s32 a1);

void func_001284F0(s32 a0) {
    s32 o;
    f32 a;
    if (*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_00421f38 + 0x21c) + 0x20) != 5) return;
    o = a0 + 0x77ee0;
    av1_fn_00343b40(o);
    av1_fn_00343d20(o, (const char *)av1_g_003f1a48);
    a = av1_fn_0033f728() * 0.5f;
    av1_fn_00340248(o, a, av1_fn_0033f760() * 0.9f);
    av1_fn_003456d0(o, 20.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    av1_fn_003402e0(o, 0.5f, 0.5f);
    av1_fn_00340f80(o);
    av1_fn_00340fc8(o, 0);
    av1_fn_00334b58(*(s32 *)PS2_PTR(a0 + 0x78050) + 0x304, 1);
    av1_fn_00334750(*(s32 *)PS2_PTR(a0 + 0x78050) + 0x304, 0.0f, 1.0f);
    av1_fn_00334750(*(s32 *)PS2_PTR(a0 + 0x78050) + 0x304, 2.0f, 1.0f);
    av1_fn_00334750(*(s32 *)PS2_PTR(a0 + 0x78050) + 0x304, 5.0f, 0.0f);
    av1_fn_00334bb8(*(s32 *)PS2_PTR(a0 + 0x78050) + 0x304, 0);
}
