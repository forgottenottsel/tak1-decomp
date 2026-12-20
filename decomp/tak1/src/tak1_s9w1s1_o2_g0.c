#include "ps2_types.h"

extern u8 av1_g_00419680[];
extern u8 av1_g_00419788[];
extern u8 av1_s9w1s1_g_00419680[];
extern u8 av1_s9w1s1_g_00419788[];
extern void * av1_fn_00334288(u8 *a0);
extern void *av1_s9w1s1_fn_00334288(u8 *a0);
extern void av1_fn_0021d098(s32 a0);
extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_002df488(void *a0, void *a1, void *a2);
extern void av1_fn_002df550(u8 *self, u8 *prev);
extern void av1_fn_002e7688(s32 a0, s32 a1, s32 a2, s32 a3);
extern void av1_fn_00334bb8(u8 *a0, s32 a1);
extern void av1_s9w1s1_fn_0021d098(s32 a0);
extern void av1_s9w1s1_fn_0021d2b8(void *a0);
extern void av1_s9w1s1_fn_002df488(void *a0, s32 a1, void *a2);
extern void av1_s9w1s1_fn_002df550(u8 *self, u8 *prev);
extern void av1_s9w1s1_fn_00334bb8(u8 *a0, s32 a1);

void av1_s9w1s1_00108008(u8 *arg0, s32 arg1) {
    s32 var_v0;

    if (*(s32 *)(arg0 + 0x1C4) != 0) {
        var_v0 = *(s32 *)(arg0 + 0x1C8);
        if (var_v0 > 0) {
            do {
                var_v0 -= 1;
            } while (var_v0 != 0);
        }
        av1_s9w1s1_fn_0021d098(*(s32 *)(arg0 + 0x1C4));
        *(s32 *)(arg0 + 0x1C4) = 0;
    }
    if (arg1 & 1) {
        av1_s9w1s1_fn_0021d2b8(arg0);
    }
}
void av1_s9w1s1_002e7688(s32 arg0, u8 *arg1, u8 **arg2, s32 arg3) {
    u8 *temp_s0;
    u8 *child;

    temp_s0 = *(u8 **)(arg1 + 0x1DC);
    if (*(s32 *)(temp_s0 + 0x40) != arg3) {
        av1_s9w1s1_fn_002df488(temp_s0, arg3, *arg2);
        *(s32 *)(temp_s0 + 0x40) = arg3;
    } else if (*(u8 **)(temp_s0 + 0x10) != *arg2) {
        av1_s9w1s1_fn_002df550(temp_s0, *arg2);
    }
    *arg2 = temp_s0;
    child = *(u8 **)(temp_s0 + 0x24);
    if (child != 0) {
        av1_s9w1s1_002e7688(arg0, child, arg2, arg3);
    }
    child = *(u8 **)(temp_s0 + 0x28);
    if (child != 0) {
        av1_s9w1s1_002e7688(arg0, child, arg2, arg3);
    }
}
void av1_s9w1s1_002edb48(u8 *arg0, s32 arg1, f32 *arg2) {
    *(s32 *)(arg0 + 0xD0) = arg1;
    if (arg1 != 0) {
        f32 *dst = (f32 *)(arg0 + 0xE0);
        dst[0] = arg2[0];
        dst[1] = arg2[1];
        dst[2] = arg2[2];
        dst[3] = arg2[3];
        dst[4] = arg2[4];
        dst[5] = arg2[5];
        dst[6] = arg2[6];
        dst[7] = arg2[7];
        dst[8] = arg2[8];
        dst[9] = arg2[9];
        dst[10] = arg2[10];
        dst[11] = arg2[11];
        dst[12] = arg2[12];
        dst[13] = arg2[13];
        dst[14] = arg2[14];
        dst[15] = arg2[15];
    } else {
        f32 *dst = (f32 *)(arg0 + 0x140);
        dst[0] = arg2[0];
        dst[1] = arg2[1];
        dst[2] = arg2[2];
        dst[3] = arg2[3];
        dst[4] = arg2[4];
        dst[5] = arg2[5];
        dst[6] = arg2[6];
        dst[7] = arg2[7];
        dst[8] = arg2[8];
        dst[9] = arg2[9];
        dst[10] = arg2[10];
        dst[11] = arg2[11];
        dst[12] = arg2[12];
        dst[13] = arg2[13];
        dst[14] = arg2[14];
        dst[15] = arg2[15];
    }
}
u8 * av1_s9w1s1_0033e228(u8 *arg0) {
    s32 var_s2;
    s32 var_s2_2;
    u8 *var_s0;
    u8 *var_s0_2;

    (*(u8 **)(arg0 + 0xB44)) = av1_s9w1s1_g_00419680;
    av1_s9w1s1_fn_00334288(arg0);
    (*(u8 **)(arg0 + 0x2C)) = av1_s9w1s1_g_00419788;
    av1_s9w1s1_fn_00334288(arg0 + 0x34);
    av1_s9w1s1_fn_00334288(arg0 + 0x64);
    av1_s9w1s1_fn_00334288(arg0 + 0x94);
    av1_s9w1s1_fn_00334288(arg0 + 0xC4);
    av1_s9w1s1_fn_00334288(arg0 + 0xF4);
    av1_s9w1s1_fn_00334288(arg0 + 0x124);
    av1_s9w1s1_fn_00334288(arg0 + 0x154);
    av1_s9w1s1_fn_00334288(arg0 + 0x184);
    av1_s9w1s1_fn_00334288(arg0 + 0x1B4);
    av1_s9w1s1_fn_00334288(arg0 + 0x1E4);
    av1_s9w1s1_fn_00334288(arg0 + 0x214);
    av1_s9w1s1_fn_00334288(arg0 + 0x244);
    av1_s9w1s1_fn_00334288(arg0 + 0x274);
    av1_s9w1s1_fn_00334288(arg0 + 0x2A4);
    av1_s9w1s1_fn_00334288(arg0 + 0x2D4);
    av1_s9w1s1_fn_00334288(arg0 + 0x304);
    av1_s9w1s1_fn_00334288(arg0 + 0x334);
    av1_s9w1s1_fn_00334288(arg0 + 0x364);
    av1_s9w1s1_fn_00334288(arg0 + 0x394);
    var_s0 = arg0 + 0x3C4;
    var_s2 = 3;
    do {
        var_s2 -= 1;
        av1_s9w1s1_fn_00334288(var_s0);
        av1_s9w1s1_fn_00334288(var_s0 + 0x30);
        av1_s9w1s1_fn_00334288(var_s0 + 0x60);
        av1_s9w1s1_fn_00334288(var_s0 + 0x90);
        av1_s9w1s1_fn_00334288(var_s0 + 0xC0);
        av1_s9w1s1_fn_00334288(var_s0 + 0xF0);
        av1_s9w1s1_fn_00334288(var_s0 + 0x120);
        av1_s9w1s1_fn_00334288(var_s0 + 0x150);
        var_s0 += 0x180;
    } while (var_s2 != -1);
    var_s0_2 = arg0 + 0x9C4;
    var_s2_2 = 3;
    do {
        var_s2_2 -= 1;
        av1_s9w1s1_fn_00334288(var_s0_2);
        av1_s9w1s1_fn_00334288(var_s0_2 + 0x30);
        var_s0_2 += 0x60;
    } while (var_s2_2 != -1);
    return arg0;
}
void av1_s9w1s1_0033ebb8(u8 *arg0, s32 arg1) {
    s32 i;

    av1_s9w1s1_fn_00334bb8(arg0, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x34, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x64, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x94, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0xC4, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0xF4, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x124, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x244, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x274, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x2A4, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x2D4, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x304, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x334, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x364, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x394, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x214, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x154, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x184, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x1B4, arg1);
    av1_s9w1s1_fn_00334bb8(arg0 + 0x1E4, arg1);
    for (i = 0; i < 4; i++) {
        av1_s9w1s1_fn_00334bb8(arg0 + 0x3C4 + i * 0x180, arg1);
        av1_s9w1s1_fn_00334bb8(arg0 + 0x3F4 + i * 0x180, arg1);
        av1_s9w1s1_fn_00334bb8(arg0 + 0x424 + i * 0x180, arg1);
        av1_s9w1s1_fn_00334bb8(arg0 + 0x454 + i * 0x180, arg1);
        av1_s9w1s1_fn_00334bb8(arg0 + 0x484 + i * 0x180, arg1);
        av1_s9w1s1_fn_00334bb8(arg0 + 0x4B4 + i * 0x180, arg1);
        av1_s9w1s1_fn_00334bb8(arg0 + 0x4E4 + i * 0x180, arg1);
        av1_s9w1s1_fn_00334bb8(arg0 + 0x514 + i * 0x180, arg1);
        av1_s9w1s1_fn_00334bb8(arg0 + 0x9C4 + i * 0x60, arg1);
        av1_s9w1s1_fn_00334bb8(arg0 + 0x9F4 + i * 0x60, arg1);
    }
}
