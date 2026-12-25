#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#ifdef __mips__
extern s32 av1_gp_0042c460;
#else
extern u8 av1_gp_0042c460[16];
#endif
extern volatile s32 av1_gp_0042c470;
extern u8 av1_g_00423c10[];
extern u8 av1_g_004442a8[];
extern u8 *av1_fn_002be530(u8 *a0, s32 a1, u8 *a2);
extern void av1_fn_002c3920(u8 *a0, s32 a1, s32 a2, u8 *a3, u8 *a4);
extern void av1_fn_0032cd78(u8 *a0, s32 a1, s32 a2, f32 f12);

void func_00162898(u8 *a0, s32 a1) {
    u8 *p = *(u8 **)(a0 + 0xc8);
    u8 *sheep = av1_fn_002be530(*(u8 **)(p + 0xa4), a1, av1_g_00423c10);
    ps2_u128 v;
    f32 vx, vy, vz;
    f32 *m;
    f32 rx, ry, rz;
    ps2_u128 out;
    ps2_u128 *gp_vec;

    av1_fn_002c3920(av1_g_004442a8, 0x20027, 0, p, sheep ? (sheep + 0x200) : 0);
    av1_fn_0032cd78(sheep, 0, 0xff, 1.0f);
    gp_vec = (ps2_u128 *)(void *)&av1_gp_0042c460;
    if (av1_gp_0042c470 == 0) {
        ps2_u128 t;
        f32 fm2 = -2.0f;
        f32 f0 = 0.0f;
        f32 fh = 0.5f;
        PS2_MMI_PEXTLW_NV(t, f0, fm2);
        PS2_MMI_PEXTLW_NV(t, fh, t);
        *(volatile ps2_u128 *)gp_vec = t;
        av1_gp_0042c470 = 1;
    }
    v = PS2_LQ(gp_vec);
    m = (f32 *)(p + 0x50);
    PS2_MMI_W0_F(vx, v);
    PS2_MMI_PROT3W_W1_NV(vy, v);
    PS2_MMI_PEXTUW_Z_W2_NV(vz, v);
    rx = vx * m[0] + vy * m[3] + vz * m[6];
    ry = vx * m[1] + vy * m[4] + vz * m[7];
    rz = vx * m[2] + vy * m[5] + vz * m[8];
    PS2_MMI_PEXTLW_NV(out, rz, rx);
    PS2_MMI_PEXTLW_NV(out, ry, out);
    PS2_SQ(sheep + 0x80, out);
}
