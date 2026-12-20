#include "ps2_types.h"

extern s32 av1_s9w7s1_fn_0021d778(void *, u32, s32, u16);
extern s32 av1_s9w7s1_fn_0021e540(void *, void *);
extern s32 av1_s9w7s1_fn_0021e820(void *);
extern s32 av1_s9w7s1_fn_00380c84(s32, s32, u32);
extern void *av1_s9w7s1_fn_0021e198(s32, s32);
extern void av1_s9w7s1_fn_0021e470(void *a0, void *a1);

struct av1_s9w7s1_21d910_a0 {
    u8 pad0[0xC];
    s32 fC;
};

struct av1_s9w7s1_21d910_a1 {
    u8 pad0[0x4];
    s32 f4;
    u8 pad8[0x2];
    u16 fA;
    u32 fC;
};

s32 av1_s9w7s1_0021d910(void *arg0, void *arg1, u32 arg2, s32 arg3) {
    s32 temp_v0;
    u32 sp14;
    void *temp_v0_2;
    s32 sp1C;
    s32 sp20;

    temp_v0 = av1_s9w7s1_fn_0021d778(arg0, arg2, arg3, ((struct av1_s9w7s1_21d910_a1 *)arg1)->fA);
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0_2 = av1_s9w7s1_fn_0021e198(((struct av1_s9w7s1_21d910_a0 *)arg0)->fC, temp_v0);
    sp1C = av1_s9w7s1_fn_0021e820(arg1);
    sp20 = av1_s9w7s1_fn_0021e820(temp_v0_2);
    if (((struct av1_s9w7s1_21d910_a1 *)temp_v0_2)->fC < ((struct av1_s9w7s1_21d910_a1 *)arg1)->fC) {
        sp14 = arg2;
    } else {
        sp14 = ((struct av1_s9w7s1_21d910_a1 *)arg1)->fC - (sp1C - ((struct av1_s9w7s1_21d910_a1 *)arg1)->f4);
        if (sp14 > arg2) {
            sp14 = arg2;
        }
    }
    av1_s9w7s1_fn_00380c84(sp20, sp1C, sp14);
    av1_s9w7s1_fn_0021e470(&((struct av1_s9w7s1_21d910_a0 *)arg0)->fC, arg1);
    av1_s9w7s1_fn_0021e540(arg0, arg1);
    return av1_s9w7s1_fn_0021e820(temp_v0_2);
}
