#include "ps2_types.h"

extern f32 av1_fn_0026d020(f32 *p0, f32 f0, f32 f1, f32 f2);
extern f32 av1_s9w1s2_fn_0026d020(u8 *p0, f32 f0, f32 f1, f32 f2);

u8 * av1_s9w1s2_0026c948(u8 *arg0) {
    s32 i;
    u8 *temp_v0;
    u8 *temp_v1;

    *(s32 *)(arg0 + 4) = 0;
    *(s32 *)(arg0 + 0) = 0;
    *(s8 *)(arg0 + 8) = 0;
    *(s32 *)(arg0 + 0xC) = 0;
    i = 7;
    do {
        i -= 1;
    } while (i != -1);
    temp_v0 = arg0 + 0x2A4;
    temp_v1 = arg0 + 0x2C0;
    *(s32 *)(temp_v0 + 4) = 0;
    *(s32 *)(arg0 + 0x2A4) = 0;
    *(s32 *)(temp_v0 + 0xC) = 0;
    *(s8 *)(temp_v0 + 8) = 0;
    *(s32 *)(temp_v1 + 4) = 0;
    *(s32 *)(arg0 + 0x2C0) = 0;
    *(s32 *)(temp_v1 + 0xC) = 0;
    *(s8 *)(temp_v1 + 8) = 0;
    *(s32 *)(arg0 + 0x10) = 0;
    *(s32 *)(arg0 + 0x2A0) = 0;
    av1_s9w1s2_fn_0026d020(arg0, 15.0f, 10.0f, 2.0f);
    return arg0;
}
