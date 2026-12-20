#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00428040;
extern s32 av1_gp_00428060;
extern u32 av1_g_0042cb78;
extern s32 av1_g_0042cb70;
extern u32 av1_g_0042cb74;
extern s32 av1_g_0042cb8c;
extern s32 av1_g_0042cbac;
extern s32 av1_g_0042cbb8;
extern u8 av1_g_002231b0[];
extern s32 av1_fn_002235a0(s32 fn);
extern void av1_fn_00390218(void);
extern s32 av1_fn_00390260(void);
extern u32 av1_g_70000000[];
extern u32 av1_g_70000004[];
extern u32 av1_g_70000008[];
extern u32 av1_g_7000000c[];
extern u32 av1_g_70000014[];
extern u32 av1_g_7000001c[];
extern u32 av1_g_70000020[];
extern u32 av1_g_70000024[];
extern u32 av1_g_70000028[];
extern u8 av1_g_70000080[];
extern u32 av1_g_70002080[];
extern u32 av1_g_70002084[];

void func_00222528(void) {
    if (av1_gp_00428040 != 0) return;
    if (av1_g_70000004[0] == 0) {
        u32 v = (av1_g_70000000[0] << 12) + PS2_ADDR(av1_g_70000080);
        av1_g_70000004[0] = v;
        av1_g_70000008[0] = v;
        av1_g_7000000c[0] = v + 0xff0;
    }
    av1_g_0042cb70 = 1;
    av1_g_0042cb74 = 0xffffffffU;
    av1_g_0042cb78 = 0xffffffffU;
    *(volatile s32 *)&av1_g_0042cb8c += av1_fn_002235a0(PS2_ADDR(av1_g_002231b0));
    if (*(volatile s32 *)&av1_gp_00428060 == 0) av1_fn_00390218();
    av1_gp_00428040 = 1;
    av1_g_0042cbb8 = av1_g_0042cbac;
    (*(volatile u32 *)av1_g_70002080)++;
    av1_g_0042cbac = 0;
    if ((*(volatile u32 *)av1_g_70000024) == 0) {
        if ((*(volatile u32 *)av1_g_70002084) < (*(volatile u32 *)av1_g_70002080)) {
            if ((*(volatile u32 *)av1_g_70000014) == 0) (*(volatile u32 *)av1_g_70002084)++;
        }
    } else {
        (*(volatile u32 *)av1_g_7000001c) = (*(volatile u32 *)av1_g_70000024);
        (*(volatile u32 *)av1_g_70000020) = (*(volatile u32 *)av1_g_70000028);
        (*(volatile u32 *)av1_g_70000024) = 0;
        (*(volatile u32 *)av1_g_70000028) = 0;
    }
    if (av1_gp_00428060 == 0) av1_fn_00390260();
}
