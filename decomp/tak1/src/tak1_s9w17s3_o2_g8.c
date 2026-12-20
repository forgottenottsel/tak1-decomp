#include "ps2_types.h"

extern s32 av1_s9w17s3_fn_00108008(s32 a0, s32 a1);
extern s32 av1_s9w17s3_fn_0021d098(s32 a0);
extern s32 av1_s9w17s3_fn_0028cfa0(u8 *obj, s32 flag);
extern s32 av1_s9w17s3_fn_002a0780(void);
extern s32 av1_s9w17s3_gp_00420b04;
extern u8 av1_s9w17s3_g_0043f9a0[];
extern u8 av1_s9w17s3_g_00440c54[];
extern void av1_s9w17s3_fn_0010cf08(u8 *a0);
extern void av1_s9w17s3_fn_0010db10(u8 *a0);
extern void av1_s9w17s3_fn_002a06d0(void);

s32 av1_s9w17s3_0010cd80(u8 *arg0, s32 arg1) {
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_s4;
    u32 temp_v1;
    s32 var_s2;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    s32 *var_s0;
    u8 *g_timer;

    temp_a0 = *(u8 **)(arg0 + 0x20);
    temp_s4 = (*(u32 *)(arg0 + 0x0C) != 0U);
    if (temp_a0 != NULL) {
        av1_s9w17s3_fn_0028cfa0(temp_a0, 0);
    }
    temp_a0_2 = *(u8 **)(arg0 + 0x24);
    if (temp_a0_2 != NULL) {
        av1_s9w17s3_fn_0028cfa0(temp_a0_2, 0);
    }
    temp_a0_3 = *(u8 **)(arg0 + 0x28);
    if (temp_a0_3 != NULL) {
        av1_s9w17s3_fn_0028cfa0(temp_a0_3, 0);
    }
    temp_a0_4 = *(s32 *)(arg0 + 4);
    if (temp_a0_4 != 0) {
        av1_s9w17s3_fn_0021d098(temp_a0_4);
    }
    *(s32 *)(arg0 + 0x0C) = 0;
    *(u8 **)(arg0 + 0x20) = NULL;
    *(u8 **)(arg0 + 0x24) = NULL;
    *(u8 **)(arg0 + 0x28) = NULL;
    *(s32 *)(arg0 + 4) = 0;
    av1_s9w17s3_gp_00420b04 = 0;
    av1_s9w17s3_fn_0010cf08(arg0);
    if (arg1 != 0) {
        var_s0 = (s32 *)(arg0 + 0x90);
        var_s2 = 4;
        do {
            temp_a0_5 = *var_s0;
            if (temp_a0_5 != 0) {
                av1_s9w17s3_fn_00108008(temp_a0_5, 3);
            }
            *var_s0 = 0;
            var_s2 -= 1;
            var_s0 += 1;
        } while (var_s2 >= 0);
    }
    g_timer = av1_s9w17s3_g_0043f9a0;
    *(s32 *)(g_timer + 0x48) = 0x64;
    if (*(u32 *)(arg0 + 0x2C) & 0x40U) {
        av1_s9w17s3_fn_002a06d0();
    }
    if (*(u32 *)(arg0 + 0x2C) & 0x80U) {
        av1_s9w17s3_fn_002a0780();
    }
    if (*(u32 *)(arg0 + 0x2C) & 0x200U) {
        av1_s9w17s3_g_00440c54[0] = 1;
    }
    temp_v1 = *(u32 *)(arg0 + 0x2C);
    *(u32 *)(arg0 + 0x2C) = temp_v1 & 0xFFFFFD3FU;
    if (!(temp_v1 & 0x100U)) {
        av1_s9w17s3_fn_0010db10(arg0);
    }
    *(u32 *)(arg0 + 0x2C) &= 0xFFFE77FFU;
    return temp_s4;
}
