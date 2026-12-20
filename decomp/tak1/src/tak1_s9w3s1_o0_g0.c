#include "ps2_types.h"

extern s16 av1_s9w3s1_g_0042cf8c;
extern s16 av1_s9w3s1_g_0042cf90;
extern u8 av1_s9w3s1_g_0041bdf8[];
extern u8 av1_s9w3s1_g_0041be28[];
extern void av1_s9w3s1_fn_0035ac40(s32 a0);
extern void av1_s9w3s1_fn_0035acc8(void);
extern void av1_s9w3s1_fn_0035aef8(s32 a0);
extern void av1_s9w3s1_fn_0035fbc0(s32 a0, s16 a1, s16 a2);
extern void av1_s9w3s1_fn_00362138(void);
extern void av1_s9w3s1_fn_003621d8(void);
extern void av1_s9w3s1_fn_0038d258(const void *fmt, ...);

s32 av1_s9w3s1_00360af8(s16 arg0, s16 arg1, s16 arg2) {
    if (arg0 < 0 || arg0 >= 0x30) {
        av1_s9w3s1_fn_0038d258(av1_s9w3s1_g_0041bdf8);
        av1_s9w3s1_fn_0038d258(av1_s9w3s1_g_0041be28, arg0);
        return -1;
    }
    av1_s9w3s1_fn_00362138();
    av1_s9w3s1_fn_0035fbc0(arg0, arg1, arg2);
    av1_s9w3s1_fn_0035ac40(0x60);
    av1_s9w3s1_fn_0035aef8(arg0);
    av1_s9w3s1_fn_0035aef8(av1_s9w3s1_g_0042cf8c);
    av1_s9w3s1_fn_0035aef8(av1_s9w3s1_g_0042cf90);
    av1_s9w3s1_fn_0035acc8();
    av1_s9w3s1_fn_003621d8();
    return 0;
}
