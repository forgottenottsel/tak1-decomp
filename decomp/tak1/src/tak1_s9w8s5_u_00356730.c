#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_s9w8s5_fn_0021c3b8(void *a0, s32 a1);
extern void *av1_s9w8s5_fn_002db348(void);
extern u8 av1_s9w8s5_fn_0034f300(void *self, void *a1);
extern void av1_s9w8s5_fn_0034fdd8(u32 val);
extern s32 av1_s9w8s5_fn_00357bf0(void *a0);
extern s32 av1_s9w8s5_fn_00357d80(s32 a0);
extern void av1_s9w8s5_fn_003592d8(void *a0, void *a1, void *a2);
extern s32 av1_s9w8s5_fn_0035a8e0(void);
extern void av1_s9w8s5_fn_0035bf80(void);
extern void av1_s9w8s5_fn_0035bfd0(s32 a0, s32 a1, s32 a2);
extern void av1_s9w8s5_fn_0035c1b0(s32 a0);
extern void av1_s9w8s5_fn_0035dfd8(s32 a0);
extern void av1_s9w8s5_fn_0035e4c8(s32 a0);
extern void av1_s9w8s5_fn_00360940(s32 a0);
extern void av1_s9w8s5_fn_00361200(s32 a0, u32 a1);
extern void av1_s9w8s5_fn_00361ff0(void *a0, void *a1);
extern void av1_s9w8s5_fn_0038d9b0(s32 a0);
extern s32 av1_s9w8s5_fn_0038f9b8(void);
extern u8 av1_s9w8s5_gp_0042bc18[4];
extern u8 av1_s9w8s5_gp_0042bc20[4];
extern u8 av1_s9w8s5_gp_0042bc30[4];
extern u8 av1_s9w8s5_gp_0042bc38[4];
extern u8 av1_s9w8s5_g_00357eb0[];
extern u8 av1_s9w8s5_g_00357f40[];
extern u8 av1_s9w8s5_g_00357f98[];
extern u8 av1_s9w8s5_g_0041a470[];

struct av1_s9w8s5_00356730_vslot {
    s16 delta;
    s16 pad2;
    s32 fn;
};

struct av1_s9w8s5_00356730_obj {
    u8 pad0[0x2c];
    u8 f2c;
    u8 pad2d[3];
    s32 f30;
    s32 f34;
    s32 f38;
    u8 pad3c[4];
    s32 f40;
    s32 f44;
    u8 pad48[0xc5c];
    u8 fca4[4];
};

s32 av1_s9w8s5_00356730(register struct av1_s9w8s5_00356730_obj *a0, s32 a1) {
    u8 tmp;
    register struct av1_s9w8s5_00356730_vslot *s1;
    register u8 *s2;

    av1_s9w8s5_fn_0038d9b0(0);
    av1_s9w8s5_fn_0038f9b8();
    if (av1_s9w8s5_fn_00357bf0(a0) == 0) {
        av1_s9w8s5_fn_003592d8(a0, av1_s9w8s5_gp_0042bc18, av1_s9w8s5_gp_0042bc20);
        return 0;
    }
    av1_s9w8s5_fn_00361ff0(av1_s9w8s5_g_00357f40, av1_s9w8s5_g_00357f98);
    if (av1_s9w8s5_fn_0035a8e0() < 0) {
        av1_s9w8s5_fn_003592d8(a0, av1_s9w8s5_gp_0042bc18, av1_s9w8s5_g_0041a470);
        return 0;
    }
    av1_s9w8s5_fn_0035bf80();
    s2 = (u8 *)av1_s9w8s5_fn_002db348();
    s1 = (struct av1_s9w8s5_00356730_vslot *)(*(u8 **)(s2 + 0xa8) + 0x18);
    if (PS2_CALLFN(s32, (void *), s1->fn)(s2 + s1->delta) != 0) {
        av1_s9w8s5_fn_0035e4c8(2);
    } else {
        av1_s9w8s5_fn_0035e4c8(1);
    }
    av1_s9w8s5_fn_0035e4c8(5);
    av1_s9w8s5_fn_0035bfd0(0, 3, 0x12c);
    av1_s9w8s5_fn_00361200(0x132, 0x200000U);
    av1_s9w8s5_fn_0035c1b0(5);
    av1_s9w8s5_fn_00360940(0);
    av1_s9w8s5_fn_00360940(1);
    av1_s9w8s5_fn_0035dfd8(0);
    av1_s9w8s5_fn_0035dfd8(1);
    a0->f34 = 0;
    a0->f30 = 0;
    a0->f38 = 0;
    a0->f40 = 0;
    a0->f44 = -1;
    while (av1_s9w8s5_fn_00357d80(1) == 0) {
    }
    av1_s9w8s5_fn_0021c3b8(av1_s9w8s5_g_00357eb0, 0);
    tmp = av1_s9w8s5_fn_0034f300(a0->fca4, av1_s9w8s5_gp_0042bc30);
    tmp = av1_s9w8s5_fn_0034f300(a0->fca4, av1_s9w8s5_gp_0042bc38);
    (void)a1;
    (void)tmp;
    a0->f2c = 0;
    av1_s9w8s5_fn_0034fdd8(0U);
    return 1;
}
