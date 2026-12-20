#include "ps2_types.h"

extern void av1_s9w7s2_fn_002d7fb0(u8 *a0, u8 *a1, s32 a2, s32 a3);
extern void av1_s9w7s2_fn_002d7fb8(u8 *self, s32 idx, s32 val);
extern void av1_s9w7s2_fn_00334750(u8 *a0, f32 f0, f32 f1);
extern void av1_s9w7s2_fn_00334b58(u8 *obj, s32 enable);
extern void av1_s9w7s2_fn_00334bb8(u8 *a0, s32 a1);
extern void av1_s9w7s2_fn_0033f238(u8 *arg0);

void av1_s9w7s2_002d7e38(void *arg0) {
    u8 *p = (u8 *)arg0;

    av1_s9w7s2_fn_002d7fb0(p, p + 0x30, *(s32 *)(p + 0x88), *(s32 *)(p + 0x8C));
    av1_s9w7s2_fn_002d7fb0(p, p + 0x2C, *(s32 *)(p + 0x94), *(s32 *)(p + 0x90));
    av1_s9w7s2_fn_002d7fb0(p, p + 0x38, *(s32 *)(p + 0x9C), *(s32 *)(p + 0xA0));
    av1_s9w7s2_fn_002d7fb0(p, p + 0x34, *(s32 *)(p + 0xA8), *(s32 *)(p + 0xA4));
    av1_s9w7s2_fn_002d7fb8(p, 2, *(s32 *)(p + 0x7C));
    av1_s9w7s2_fn_002d7fb8(p, 4, *(s32 *)(p + 0x78));
    av1_s9w7s2_fn_002d7fb8(p, 1, *(s32 *)(p + 0x80));
    av1_s9w7s2_fn_002d7fb8(p, 3, *(s32 *)(p + 0x84));
    av1_s9w7s2_fn_002d7fb8(p, 5, *(s32 *)(p + 0xBC));
    av1_s9w7s2_fn_002d7fb8(p, 6, *(s32 *)(p + 0xB0));
    av1_s9w7s2_fn_002d7fb8(p, 7, *(s32 *)(p + 0xB4));
    av1_s9w7s2_fn_002d7fb8(p, 8, *(s32 *)(p + 0xB8));
    av1_s9w7s2_fn_002d7fb8(p, 9, *(s32 *)(p + 0xC0));
    av1_s9w7s2_fn_002d7fb8(p, 0xA, *(s32 *)(p + 0xC4));
    av1_s9w7s2_fn_002d7fb8(p, 0xB, *(s32 *)(p + 0xC8));
    av1_s9w7s2_fn_002d7fb8(p, 0xC, *(s32 *)(p + 0xCC));
    av1_s9w7s2_fn_002d7fb8(p, 0xF, *(s32 *)(p + 0x98));
    av1_s9w7s2_fn_002d7fb8(p, 0x10, *(s32 *)(p + 0xAC));
    av1_s9w7s2_fn_002d7fb8(p, 0xD, *(s32 *)(p + 0xD0));
    av1_s9w7s2_fn_002d7fb8(p, 0xE, *(s32 *)(p + 0xD4));
}
void av1_s9w7s2_0033a478(void *arg0, s32 arg1, f32 fparg0) {
    u8 *p = (u8 *)arg0;
    u8 *temp_v0;

    *(s8 *)(p + 0x6F74) = 0;
    av1_s9w7s2_fn_0033f238(*(u8 **)(p + 0x190));
    if (arg1 == 0) {
        av1_s9w7s2_fn_00334b58(*(u8 **)(p + 0x190) + 0xF4, 1);
        av1_s9w7s2_fn_00334750(*(u8 **)(p + 0x190) + 0xF4, 0.0f, 1.0f);
        av1_s9w7s2_fn_00334750(*(u8 **)(p + 0x190) + 0xF4, fparg0, 0.0f);
        av1_s9w7s2_fn_00334bb8(*(u8 **)(p + 0x190) + 0xF4, 0);
        av1_s9w7s2_fn_00334b58(*(u8 **)(p + 0x190) + 0x124, 1);
        av1_s9w7s2_fn_00334750(*(u8 **)(p + 0x190) + 0x124, 0.0f, 1.0f);
        av1_s9w7s2_fn_00334750(*(u8 **)(p + 0x190) + 0x124, fparg0, 0.0f);
        av1_s9w7s2_fn_00334bb8(*(u8 **)(p + 0x190) + 0x124, 0);
        av1_s9w7s2_fn_00334b58(*(u8 **)(p + 0x190) + 0x304, 1);
        av1_s9w7s2_fn_00334750(*(u8 **)(p + 0x190) + 0x304, 0.0f, 1.0f);
        av1_s9w7s2_fn_00334750(*(u8 **)(p + 0x190) + 0x304, fparg0 * 0.7f, 1.0f);
        av1_s9w7s2_fn_00334750(*(u8 **)(p + 0x190) + 0x304, fparg0, 0.0f);
        av1_s9w7s2_fn_00334bb8(*(u8 **)(p + 0x190) + 0x304, 0);
    }
    temp_v0 = *(u8 **)(p + 0x10);
    (*(void (**)(void *))(temp_v0 + 0x12C))(p + *(s16 *)(temp_v0 + 0x128));
}
