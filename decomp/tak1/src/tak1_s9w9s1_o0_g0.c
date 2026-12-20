#include "ps2_types.h"

extern s32 av1_s9w9s1_fn_00218500(s32 a0, s32 a1, s32 a2);
extern s32 av1_s9w9s1_fn_0021bba0(s32 a0, s32 a1, s32 a2);
extern s32 av1_s9w9s1_fn_00221558(void *a0);
extern s32 av1_s9w9s1_fn_00359f08(void *a0);
extern u32 av1_s9w9s1_fn_00359ad8(void *a0);
extern u8 av1_s9w9s1_fn_0021b828(s32 a0, s32 a1, s32 a2);
extern void av1_s9w9s1_fn_0021d2b8(void *a0);
extern void av1_s9w9s1_fn_002215a0(s32 a0);
extern void av1_s9w9s1_fn_00359b10(void *a0, u32 a1);

s32 av1_s9w9s1_0021b000(register void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 spC;

    if (av1_s9w9s1_fn_00221558(arg0) != 0) {
        spC = (u8)(av1_s9w9s1_fn_00218500(arg1, arg2, *(s32 *)((u8 *)arg0 + 4)) == arg2);
    } else {
        spC = av1_s9w9s1_fn_0021b828(arg1, arg2, *(s32 *)((u8 *)arg0 + 4));
    }
    if (spC != 0) {
        return 1;
    } else {
        av1_s9w9s1_fn_002215a0(arg3);
        return 0;
    }
}
s32 av1_s9w9s1_0021b0d0(register void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (av1_s9w9s1_fn_00221558(arg0) != 0) {
        return 0;
    }
    if (av1_s9w9s1_fn_0021bba0(arg1, arg2, *(s32 *)((u8 *)arg0 + 4)) == 0) {
        av1_s9w9s1_fn_002215a0(arg3);
        return 0;
    }
    return 1;
}
void av1_s9w9s1_00359be8(register void *arg0, register s32 arg1) {
    if (*(u8 *)((u8 *)arg0 + 8) != 0) {
        while (av1_s9w9s1_fn_00359f08(arg0) == 0) {
            av1_s9w9s1_fn_00359b10(arg0, av1_s9w9s1_fn_00359ad8(arg0));
        }
    }
    if (arg1 & 1) {
        av1_s9w9s1_fn_0021d2b8(arg0);
        return;
    }
}
