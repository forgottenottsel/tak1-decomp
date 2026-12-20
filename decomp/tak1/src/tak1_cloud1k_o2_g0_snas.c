#include "ps2_types.h"

extern u8 av1_c1k_g_00408050[];
extern void *av1_c1k_fn_0033b5d0(u8 *a0);
extern void *av1_c1k_fn_0033f410(u8 *a0);
extern void av1_c1k_fn_0033f5a8(u8 *a0, u8 *a1);

typedef void *av1_ptr_11a348_t;

av1_ptr_11a348_t av1_c1k_0011a348(u8 *arg0) {
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s6;
    u8 *temp_s3;
#if !defined(__mips__)
    (void)temp_s3;
#endif
    u8 *var_s0;
    u8 *var_s0_2;
    u8 *var_s0_3;
    u8 *var_s0_4;
    u8 *var_s0_5;
    u8 *var_s1_5;
    u8 *var_s3;
    u8 *var_s4;

    var_s1 = 9;
    av1_c1k_fn_0033b5d0(arg0);
    *(u8 **)(arg0 + 0x1A0) = av1_c1k_g_00408050;
    av1_c1k_fn_0033b5d0(arg0 + 0xB340);
    av1_c1k_fn_0033f410(arg0 + 0x16680);
    av1_c1k_fn_0033f410(arg0 + 0x16830);
    av1_c1k_fn_0033f410(arg0 + 0x169E0);
    av1_c1k_fn_0033f410(arg0 + 0x16B90);
    av1_c1k_fn_0033f410(arg0 + 0x16D40);
    var_s0 = arg0 + 0x16EF0;
    do {
        var_s1 -= 1;
        av1_c1k_fn_0033f410(var_s0);
        var_s0 += 0x1B0;
    } while (var_s1 != -1);
    var_s1_2 = 9;
    var_s0_2 = arg0 + 0x17FD0;
    do {
        var_s1_2 -= 1;
        av1_c1k_fn_0033f410(var_s0_2);
        var_s0_2 += 0x1B0;
    } while (var_s1_2 != -1);
    var_s1_3 = 9;
    var_s0_3 = arg0 + 0x190B0;
    do {
        var_s1_3 -= 1;
        av1_c1k_fn_0033f410(var_s0_3);
        var_s0_3 += 0x1B0;
    } while (var_s1_3 != -1);
    var_s1_4 = 9;
    var_s0_4 = arg0 + 0x1A190;
    do {
        var_s1_4 -= 1;
        av1_c1k_fn_0033f410(var_s0_4);
        var_s0_4 += 0x1B0;
    } while (var_s1_4 != -1);
    av1_c1k_fn_0033f5a8(arg0 + 0x1C0, arg0 + 0xB340);
    var_s6 = 9;
    av1_c1k_fn_0033f5a8(arg0 + 0x1C0, arg0 + 0x16680);
    av1_c1k_fn_0033f5a8(arg0 + 0x1C0, arg0 + 0x16830);
    av1_c1k_fn_0033f5a8(arg0 + 0x1C0, arg0 + 0x169E0);
    av1_c1k_fn_0033f5a8(arg0 + 0x1C0, arg0 + 0x16B90);
    av1_c1k_fn_0033f5a8(arg0 + 0x1C0, arg0 + 0x16D40);
    var_s4 = arg0 + 0x1A190;
    var_s3 = arg0 + 0x190B0;
    var_s1_5 = arg0 + 0x17FD0;
    var_s0_5 = arg0 + 0x16EF0;
    do {
        av1_c1k_fn_0033f5a8(arg0 + 0x1C0, var_s0_5);
        var_s0_5 += 0x1B0;
        av1_c1k_fn_0033f5a8(arg0 + 0x1C0, var_s1_5);
        var_s1_5 += 0x1B0;
        av1_c1k_fn_0033f5a8(arg0 + 0x1C0, var_s3);
        var_s3 += 0x1B0;
        av1_c1k_fn_0033f5a8(arg0 + 0x1C0, var_s4);
        var_s6 -= 1;
        var_s4 += 0x1B0;
    } while (var_s6 >= 0);
    return arg0;
}
