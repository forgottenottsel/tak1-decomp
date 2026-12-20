#include "ps2_types.h"

extern s32 av1_m2c_c1_fn_00114090(void *);
extern s32 av1_m2c_c1_fn_0033f410(void *);
extern s32 av1_m2c_c1_fn_00343a58(void *);
extern u8 av1_m2c_c1_g_00406090[];
extern u8 av1_m2c_c1_g_004060f0[];

void *av1_m2c_c1_0010f310(void *arg0, s32 arg1, s32 arg2) {
    void *temp_s0;

    temp_s0 =((u8 *)(arg0)) + 0x10;
    (*(s32 *)((u8 *)(arg0) + (4))) = arg1;
    (*(s32 *)((u8 *)(arg0) + (8))) = arg2;
    (*(s32 **)((u8 *)(arg0) + (0))) = (s32 *)(av1_m2c_c1_g_00406090);
    av1_m2c_c1_fn_00114090(temp_s0);
    (*(s32 **)((u8 *)(temp_s0) + (0x1A0))) = (s32 *)(av1_m2c_c1_g_004060f0);
    av1_m2c_c1_fn_0033f410(((u8 *)(temp_s0)) + 0x49C90);
    av1_m2c_c1_fn_00343a58(((u8 *)(temp_s0)) + 0x49E40);
    return arg0;
}
