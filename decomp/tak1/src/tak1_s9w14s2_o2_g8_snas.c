#include "ps2_types.h"

extern s32 *av1_s9w14s2_fn_00226b80(s32, s32);
extern s32 av1_s9w14s2_fn_001c19a0(s32 **, s32, s32, s32, s32, s32);
extern s32 av1_s9w14s2_fn_00287fe0(u8 *, void *, f32, f32);
extern s32 av1_s9w14s2_fn_002c3920(u8 *, s32, s32, s32 **, u8 *);
extern s32 av1_s9w14s2_fn_002eea88(const u8 *self, s32 a1);
extern s32 av1_s9w14s2_g_0042820c;
extern s32 av1_s9w14s2_g_0042c6e8;
extern u8 *av1_s9w14s2_g_00421f38;
extern u8 av1_s9w14s2_fn_0033b3e0(const u8 *p0);
extern u8 av1_s9w14s2_g_00420dc0[];
extern u8 av1_s9w14s2_g_004442a8[];
extern void av1_s9w14s2_fn_001ae248(s32 *p0, s32 a1);
extern void av1_s9w14s2_fn_001b9458(s32 **p, void *v);
extern void av1_s9w14s2_fn_002c1a00(u16 *p0);
extern void av1_s9w14s2_fn_00340f18(u8 *self);

void av1_s9w14s2_0012fd68(void *arg0) {
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;

    *((u8 *)arg0 + 0x1B0) = 1;
    if (*(s32 *)((u8 *)arg0 + 0xA018) == -1) {
        *(s32 *)((u8 *)arg0 + 0xA018) = 0;
    }
    if (av1_s9w14s2_fn_0033b3e0(*(u8 **)(av1_s9w14s2_g_00421f38 + 0x38D8) + 0x807F0) != 0) {
        *((u8 *)arg0 + 0xA028) = 1;
        av1_s9w14s2_fn_00340f18(*(u8 **)(av1_s9w14s2_g_00421f38 + 0x38D8) + 0x807F0);
    }
    temp_v0 = *(u8 **)((u8 *)arg0 + 0x1A0);
    (*(void (**)(u8 *))(temp_v0 + 0x3FC))((u8 *)arg0 + *(s16 *)(temp_v0 + 0x3F8));
    temp_v0_2 = *(u8 **)((u8 *)arg0 + 0x1A0);
    (*(void (**)(u8 *))(temp_v0_2 + 0x41C))((u8 *)arg0 + *(s16 *)(temp_v0_2 + 0x418));
    temp_v0_3 = *(u8 **)((u8 *)arg0 + 0x1A0);
    (*(void (**)(u8 *))(temp_v0_3 + 0x1AC))((u8 *)arg0 + *(s16 *)(temp_v0_3 + 0x1A8));
    av1_s9w14s2_fn_00287fe0(av1_s9w14s2_g_00420dc0, NULL, 1.0f, 0.0f);
}
void av1_s9w14s2_001d8680(void *arg0) {
    u8 *v0;
    void *temp_a0_2;
    s32 g;

    av1_s9w14s2_fn_001b9458(*(s32 ***)((u8 *)arg0 + 0), (u8 *)arg0 + 8);
    av1_s9w14s2_fn_002c1a00((u16 *)(*(u8 **)((*(u8 **)((*(u8 **)((u8 *)arg0 + 0x9C)) + 0x380)) + 0xA4) + 0x108));
    v0 = *(u8 **)((*(u8 **)((u8 *)arg0 + 0x9C)) + 0x380);
    av1_s9w14s2_fn_002c3920(av1_s9w14s2_g_004442a8, 0x20013, 0, *(s32 ***)((u8 *)arg0 + 0), v0 != NULL ? v0 + 0x200 : NULL);
    *(s32 *)((*(u8 **)((*(u8 **)((u8 *)arg0 + 0x9C)) + 0x380)) + 0x5EC) = *(s32 *)((*(u8 **)((u8 *)arg0 + 0)) + 0x417C);
    if (*(s32 *)((*(u8 **)((*(u8 **)((u8 *)arg0 + 0x9C)) + 0x380)) + 0x268) == 0xC) {
        av1_s9w14s2_fn_001c19a0(*(s32 ***)((u8 *)arg0 + 0), 0x3400, 1, 1, 0, 1);
    } else {
        av1_s9w14s2_fn_001c19a0(*(s32 ***)((u8 *)arg0 + 0), 0x1700, 1, 1, 0, 1);
    }
    temp_a0_2 = *(void **)((*(u8 **)((u8 *)arg0 + 0x9C)) + 0x380);
    *(s32 *)((u8 *)temp_a0_2 + 0x10) = *(s32 *)((u8 *)temp_a0_2 + 0x10) | av1_s9w14s2_g_0042c6e8;
    av1_s9w14s2_fn_002eea88(*(const u8 **)((u8 *)arg0 + 0), *(s32 *)((*(u8 **)((u8 *)arg0 + 0x9C)) + 0x380));
    *(s32 ***)((*(u8 **)((*(u8 **)((u8 *)arg0 + 0x9C)) + 0x380)) + 0x5E4) = *(s32 ***)((u8 *)arg0 + 0);
    *((s8 *)arg0 + 0x124) = 0;
    *(s32 *)((u8 *)arg0 + 0x110) = 0;
    g = av1_s9w14s2_g_0042820c;
    *(f32 *)((u8 *)arg0 + 0x11C) = 0.4f;
    *(f32 *)((u8 *)arg0 + 0x120) = 0.4f;
    av1_s9w14s2_fn_001ae248(av1_s9w14s2_fn_00226b80(g + 0x74, 0xA), 0x05000000);
}
