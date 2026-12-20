#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

void func_0033DF60(s32 arg0, s32 arg1, s32 b, s32 c, s32 d) {
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_s1;
    void *temp_s0;
    void *temp_v1;
    void *temp_v1_2;

    temp_a1 = arg1 * 0x580;
    temp_s0 = PS2_PTR(temp_a1 + arg0 + 0x7100);
    temp_a1_2 = temp_a1 + 0x7100;
    temp_v1 = (*(void **)((u8 *)(temp_s0) + (0x1A0)));
    temp_s1 = arg0 + temp_a1_2;
    (*(void (**)(s32, s32, s32, s32))((u8 *)(temp_v1) + (0x324)))(temp_s1 + (*(s16 *)((u8 *)(temp_v1) + (0x320))), b, c, d);
    temp_v1_2 = (*(void **)((u8 *)(temp_s0) + (0x1A0)));
    (*(void (**)(s32, f32, f32))((u8 *)(temp_v1_2) + (0xE4)))(temp_s1 + (*(s16 *)((u8 *)(temp_v1_2) + (0xE0))), 0.5f, 0.5f);
}
