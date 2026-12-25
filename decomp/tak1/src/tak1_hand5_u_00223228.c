#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_gp_00428064;
extern s32 av1_gp_00428058;
extern u32 av1_fn_002235a0(void *fn);
extern u8 av1_g_00223130[];
extern s32 av1_g_0042cb8c;
extern void av1_fn_00223680(void);
extern void av1_fn_0038bf28(s32 id);
extern void av1_fn_0038b190(s32 a0, s32 a1);
extern void av1_fn_0038be58(s32 id);
extern s32 av1_g_0042cba4;
extern s32 av1_fn_0038b160(s32 a0, s32 a1);
extern s32 av1_fn_00257de8(s32 a0);
extern s32 av1_g_0042cbb4;
extern s32 av1_g_70000010[];


void func_00223228(void) {
    s32 p;
    s32 next;

    if (av1_gp_00428064 == 0) {
        av1_g_0042cb8c += av1_fn_002235a0(av1_g_00223130);
        av1_fn_00223680();
        av1_fn_00223680();
        av1_fn_00223680();
    }
    av1_fn_0038bf28(1);
    av1_fn_0038b190(1, av1_gp_00428058);
    av1_gp_00428058 = -1;
    av1_fn_0038be58(2);
    av1_fn_0038b160(2, av1_g_0042cba4);
    av1_g_0042cba4 = -1;
    p = av1_g_70000010[0];
    while (p != 0) {
        next = p;
        p = *(s32 *)PS2_PTR(p + 0xff4);
        av1_fn_00257de8(next);
        PS2_EE_NOP();
        PS2_EE_NOP();
        PS2_EE_NOP();
    }
    av1_g_70000010[0] = 0;
    av1_g_0042cbb4 = 0;
}
