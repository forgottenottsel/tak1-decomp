#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428064;
extern s32 av1_gp_00428060;
extern s32 av1_gp_00428040;
extern s32 av1_g_0042cb8c;
extern s32 av1_g_0042cbb4;
extern s32 av1_g_0042cb70;
extern u32 av1_g_0042cb74;
extern u32 av1_g_0042cb78;
extern u8 av1_g_00223130[];
extern s32 av1_fn_002235a0(s32 fn);
extern void av1_fn_00223680(void);
extern void av1_fn_00390218(void);
extern s32 av1_fn_00390260(void);
extern s32 av1_fn_00257de8(s32 a0);
extern u32 av1_g_70000010[];
extern u32 av1_g_70000014[];
extern u32 av1_g_70000018[];
extern u32 av1_g_7000001c[];
extern u32 av1_g_70000020[];
extern u32 av1_g_70000024[];
extern u32 av1_g_70000028[];
extern u32 av1_g_70002080[];
extern u32 av1_g_70002084[];
extern u32 av1_g_70002088[];

#define V(s) (*(volatile u32 *)(s))

void func_00222388(void) {
    u32 p;
    if (av1_gp_00428064 == 0) {
        av1_g_0042cb8c += av1_fn_002235a0(PS2_ADDR(av1_g_00223130));
        av1_fn_00223680();
        av1_fn_00223680();
        av1_fn_00223680();
    }
    if (*(volatile s32 *)&av1_gp_00428060 == 0) av1_fn_00390218();
    if (V(av1_g_7000001c) != 0) {
        u32 x = V(av1_g_70000020) | 0x20000000;
        u32 h = V(av1_g_70000010);
        u32 w = V(av1_g_7000001c);
        *(u32 *)PS2_PTR(x + 0xff4) = h;
        V(av1_g_70000010) = w;
        V(av1_g_7000001c) = 0;
        V(av1_g_70000020) = 0;
        PS2_EE_NOP();
    }
    if (V(av1_g_70000024) != 0) {
        u32 x = V(av1_g_70000028) | 0x20000000;
        u32 h = V(av1_g_70000010);
        u32 w = V(av1_g_70000024);
        *(u32 *)PS2_PTR(x + 0xff4) = h;
        V(av1_g_70000010) = w;
        V(av1_g_70000024) = 0;
        V(av1_g_70000028) = 0;
        PS2_EE_NOP();
    }
    if (V(av1_g_70000014) != 0) {
        u32 x = V(av1_g_70000014) | 0x20000000;
        u32 h = V(av1_g_70000010);
        u32 w = V(av1_g_70000014);
        *(u32 *)PS2_PTR(x + 0xff4) = h;
        V(av1_g_70000010) = w;
        V(av1_g_70000014) = 0;
        V(av1_g_70000018) = 0;
    }
    p = V(av1_g_70000010);
    while (p != 0) {
        u32 n = *(u32 *)PS2_PTR(p + 0xff4);
        av1_fn_00257de8(p);
        PS2_EE_NOP();
        PS2_EE_NOP();
        PS2_EE_NOP();
        p = n;
    }
    V(av1_g_70000010) = 0;
    V(av1_g_70002088) = 0;
    V(av1_g_70002084) = 0;
    V(av1_g_70002080) = 0;
    av1_g_0042cbb4 = 0;
    if (av1_gp_00428060 == 0) av1_fn_00390260();
    av1_g_0042cb70 = 1;
    av1_g_0042cb74 = 0xffffffffU;
    av1_g_0042cb78 = 0xffffffffU;
    av1_gp_00428040 = 0;
}
