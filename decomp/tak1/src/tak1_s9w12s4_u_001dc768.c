#include "ps2_types.h"

extern u8 av1_s9w12s4_g_0020e328[];
extern u8 av1_s9w12s4_g_0020e348[];
extern u8 av1_s9w12s4_g_003fcd30[];
extern u8 av1_s9w12s4_g_004016a0[];
extern u8 av1_s9w12s4_g_004017a8[];
extern u8 av1_s9w12s4_g_004017c0[];
extern u8 av1_s9w12s4_g_00426548[];
extern u8 av1_s9w12s4_g_00426550[];
extern u8 av1_s9w12s4_g_00426558[];
extern u8 av1_s9w12s4_g_00426560[];
extern u8 av1_s9w12s4_g_00426568[];
extern void av1_s9w12s4_fn_001be110(s32 a0, u8 *a1, u8 *a2, u8 *a3, s32 a4);
extern void av1_s9w12s4_fn_001c2b60(u8 *a0);

struct av1_s8_001dc768 {
    u8 b[8];
};

u8 * av1_s9w12s4_001dc768(u8 *arg0, s32 arg1, s32 arg2) {
    struct av1_s8_001dc768 t0;
    struct av1_s8_001dc768 t1;
    struct av1_s8_001dc768 t2;
    struct av1_s8_001dc768 t3;

    *(s32 *)(arg0 + 0x0) = arg1;
    *(u8 **)(arg0 + 0x4) = av1_s9w12s4_g_004016a0;
    av1_s9w12s4_fn_001c2b60(arg0 + 0x64);

    t0 = *(const struct av1_s8_001dc768 *)av1_s9w12s4_g_00426548;
    *(u8 **)(arg0 + 0xf8) = av1_s9w12s4_g_004017c0;
    *(u8 **)(arg0 + 0xfc) = arg0;
    *(struct av1_s8_001dc768 *)(arg0 + 0x100) = t0;

    t1 = *(const struct av1_s8_001dc768 *)av1_s9w12s4_g_00426550;
    *(u8 **)(arg0 + 0x108) = av1_s9w12s4_g_004017a8;
    *(u8 **)(arg0 + 0x10c) = arg0;
    *(struct av1_s8_001dc768 *)(arg0 + 0x110) = t1;

    t2 = *(const struct av1_s8_001dc768 *)av1_s9w12s4_g_00426558;
    *(u8 **)(arg0 + 0x118) = av1_s9w12s4_g_004017a8;
    *(u8 **)(arg0 + 0x11c) = arg0;
    *(struct av1_s8_001dc768 *)(arg0 + 0x120) = t2;

    t3 = *(const struct av1_s8_001dc768 *)av1_s9w12s4_g_00426560;
    *(u8 **)(arg0 + 0x128) = av1_s9w12s4_g_004017a8;
    *(u8 **)(arg0 + 0x12c) = arg0;
    *(struct av1_s8_001dc768 *)(arg0 + 0x130) = t3;

    *(s32 *)(arg0 + 0x138) = arg2;
    av1_s9w12s4_fn_001be110(*(s32 *)(arg0 + 0x0), av1_s9w12s4_g_0020e328, av1_s9w12s4_g_00426568, arg0, 0);
    av1_s9w12s4_fn_001be110(*(s32 *)(arg0 + 0x0), av1_s9w12s4_g_0020e348, av1_s9w12s4_g_003fcd30, arg0, 0);
    return arg0;
}
