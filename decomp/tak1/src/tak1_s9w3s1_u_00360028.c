#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_s9w3s1_g_0042cf94;
extern s32 av1_s9w3s1_g_0042cf98;
extern s32 av1_s9w3s1_g_0044ddfc;
extern s32 av1_s9w3s1_g_0044de00;
extern u8 av1_s9w3s1_g_0035ff98[];
extern u8 av1_s9w3s1_g_0041bcb0[];
extern u8 av1_s9w3s1_g_0041bcd0[];
extern u8 av1_s9w3s1_g_00427ef0[];
extern void av1_s9w3s1_fn_0035ac40(s32 a0);
extern void av1_s9w3s1_fn_0035acc8(void);
extern void av1_s9w3s1_fn_0035aef8(s32 a0);
extern s32 av1_s9w3s1_fn_0038b260(void *a0);
extern void av1_s9w3s1_fn_0038b280(s32 a0, s32 a1);
extern void av1_s9w3s1_fn_0038d258(const void *fmt, ...);

s32 av1_s9w3s1_00360028(s32 arg0, s32 arg1, s32 arg2) {
    struct {
        s32 status;
        s32 func;
        s32 stack;
        s32 stackSize;
        s32 gpReg;
        s32 initialPriority;
        s32 currentPriority;
        u32 attr;
        s32 option;
    } tp;

    av1_s9w3s1_g_0042cf94 = arg1;
    tp.func = PS2_ADDR(av1_s9w3s1_g_0035ff98);
    tp.initialPriority = arg0;
    tp.stack = av1_s9w3s1_g_0042cf94;
    tp.stackSize = arg2;
    tp.gpReg = PS2_ADDR(av1_s9w3s1_g_00427ef0);
    av1_s9w3s1_g_0044ddfc = 0;
    av1_s9w3s1_g_0042cf98 = av1_s9w3s1_fn_0038b260(&tp);
    if (av1_s9w3s1_g_0042cf98 > 0) {
        av1_s9w3s1_g_0044ddfc = 1;
        av1_s9w3s1_fn_0038b280(av1_s9w3s1_g_0042cf98, 0);
        av1_s9w3s1_g_0044de00 = 0;
        av1_s9w3s1_fn_0035ac40(0x51);
        av1_s9w3s1_fn_0035aef8(0);
        av1_s9w3s1_fn_0035aef8(0);
        av1_s9w3s1_fn_0035acc8();
        return 0;
    }
    av1_s9w3s1_fn_0038d258(av1_s9w3s1_g_0041bcb0);
    av1_s9w3s1_fn_0038d258(av1_s9w3s1_g_0041bcd0);
    return -1;
}
