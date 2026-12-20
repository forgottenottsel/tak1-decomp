#include "ps2_types.h"

extern u8 av1_m2c_c1_g_00417ed8[];
extern void * av1_m2c_c1_fn_00339598(u8 *a0);
extern void * av1_m2c_c1_fn_00343398(u8 *a0);
extern void av1_m2c_c1_fn_00336e58(u8 *self);

u8 *av1_m2c_c1_00336818(u8 *arg0) {
    s32 var_s2;
    u8 *var_s1;

    var_s2 = 7;
    var_s1 = arg0 + 0x18;
    av1_m2c_c1_fn_00339598(arg0);
    (*(s32 **)((u8 *)(arg0) + (0x10))) = (s32 *)(av1_m2c_c1_g_00417ed8);
    do {
        var_s2 -= 1;
        av1_m2c_c1_fn_00343398(var_s1);
        var_s1 += 0xC;
    } while (var_s2 != -1);
    av1_m2c_c1_fn_00343398(arg0 + 0x78);
    (*(s32 *)((u8 *)(arg0) + (0x14))) = 0;
    (*(u8 **)((u8 *)(arg0) + (0x84))) = arg0;
    (*(u8 **)((u8 *)(arg0) + (0x88))) = arg0;
    (*(u8 **)((u8 *)(arg0) + (0x8C))) = arg0;
    (*(s32 *)((u8 *)(arg0) + (0x90))) = 0;
    (*(s32 *)((u8 *)(arg0) + (0x94))) = 0;
    av1_m2c_c1_fn_00336e58(arg0);
    return arg0;
}
