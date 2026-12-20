#include "ps2_types.h"

extern s32 av1_s9w3s2_fn_002a8b38(u32 id);
extern s32 av1_s9w3s2_fn_002a8ba0(u32 id);
extern u32 av1_s9w3s2_fn_002a8c08(u32 handle);
extern void av1_s9w3s2_fn_002b63a8(s32 *p0);
extern void av1_s9w3s2_fn_002b63b8(u8 *a0);
extern void av1_s9w3s2_fn_0032ef68(u8 *a0, s32 a1, s32 a2, s32 a3);

void av1_s9w3s2_001a0fb0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_4;
    u32 temp_a0_5;
    u8 *temp_a0_3;
    u8 *temp_a0_6;

    if ((*(s32 *)(*(u8 **)(arg0 + 0xA4) + 0xFC)) != 0) {
        av1_s9w3s2_fn_0032ef68(arg0, arg1, arg2, arg3);
        return;
    }
    if (arg1 == 0x2000D) {
        if ((*(u8 *)(arg0 + 0x4AD)) != 0) {
            temp_a0 = (*(u32 *)(arg0 + 0x4B4));
            (*(u8 *)(arg0 + 0x4AD)) = 0U;
            (*(u8 *)(arg0 + 0x4AC)) = 0U;
            if ((temp_a0 != 0) && (av1_s9w3s2_fn_002a8c08(temp_a0) != 0)) {
                av1_s9w3s2_fn_002a8ba0((*(u32 *)(arg0 + 0x4B4)));
            }
            temp_a0_2 = (*(u32 *)(arg0 + 0x4B0));
            if ((temp_a0_2 != 0) && (av1_s9w3s2_fn_002a8c08(temp_a0_2) != 0)) {
                av1_s9w3s2_fn_002a8ba0((*(u32 *)(arg0 + 0x4B0)));
            }
            temp_a0_3 = (*(u8 **)(arg0 + 0x4B8));
            if (temp_a0_3 != 0) {
                av1_s9w3s2_fn_002b63b8(temp_a0_3);
            }
        }
    } else if (arg1 == 0x2000C) {
        if ((*(u8 *)(arg0 + 0x4AD)) == 0) {
            temp_a0_4 = (*(u32 *)(arg0 + 0x4B4));
            (*(u8 *)(arg0 + 0x4AD)) = 1U;
            (*(u8 *)(arg0 + 0x4AC)) = 0U;
            if ((temp_a0_4 != 0) && (av1_s9w3s2_fn_002a8c08(temp_a0_4) == 0)) {
                av1_s9w3s2_fn_002a8b38((*(u32 *)(arg0 + 0x4B4)));
            }
            temp_a0_5 = (*(u32 *)(arg0 + 0x4B0));
            if ((temp_a0_5 != 0) && (av1_s9w3s2_fn_002a8c08(temp_a0_5) == 0)) {
                av1_s9w3s2_fn_002a8b38((*(u32 *)(arg0 + 0x4B0)));
            }
            temp_a0_6 = (*(u8 **)(arg0 + 0x4B8));
            if (temp_a0_6 != 0) {
                av1_s9w3s2_fn_002b63a8((s32 *)temp_a0_6);
            }
        }
    }
}
