#include "ps2_types.h"

extern s16 av1_s9w7s2_g_0042cf8c;
extern s16 av1_s9w7s2_g_0042cf90;
extern s32 av1_s9w7s2_g_003e7580[];
extern u8 av1_s9w7s2_g_003e78a8[];
extern void av1_s9w7s2_fn_0035ac40(s32 a0);
extern void av1_s9w7s2_fn_0035acc8(void);
extern void av1_s9w7s2_fn_0035aef8(s16 a0);
extern void av1_s9w7s2_fn_0035af98(s32 a0);
extern void av1_s9w7s2_fn_0035faa0(s32 idx, u32 val);
extern void av1_s9w7s2_fn_0035fbc0(s32 a0, s16 a1, s16 a2);
extern void av1_s9w7s2_fn_00362138(void);
extern void av1_s9w7s2_fn_003621d8(void);

s32 av1_s9w7s2_0035b9a8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 local_1c;
    u32 local_20;

    av1_s9w7s2_fn_00362138();
    local_20 = (u32)arg1 & 0xFFFF0000U;
    arg1 &= 0xFFFF;
    if (arg1 < 0 || arg1 >= 0x30) {
        av1_s9w7s2_fn_003621d8();
        return -1;
    }
    av1_s9w7s2_g_003e78a8[arg1] = 3;
    local_1c = arg5;
    local_1c += arg6 << 8;
    av1_s9w7s2_g_003e7580[arg1] = arg0;
    av1_s9w7s2_fn_0035faa0(arg1, local_20);
    av1_s9w7s2_fn_0035fbc0(arg1, (s16)arg2, (s16)arg3);
    av1_s9w7s2_fn_0035ac40(0);
    av1_s9w7s2_fn_0035af98(arg0);
    av1_s9w7s2_fn_0035aef8((s16)arg1);
    av1_s9w7s2_fn_0035aef8(av1_s9w7s2_g_0042cf8c);
    av1_s9w7s2_fn_0035aef8(av1_s9w7s2_g_0042cf90);
    av1_s9w7s2_fn_0035aef8((s16)arg4);
    av1_s9w7s2_fn_0035aef8((s16)local_1c);
    av1_s9w7s2_fn_0035acc8();
    av1_s9w7s2_fn_003621d8();
    return 0;
}
