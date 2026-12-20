#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002be150(s32, s32, void *);
extern s32 av1_fn_002be098(s32, s32);
extern u8 av1_g_00421d50[];
extern u32 av1_fn_002dcd88(void *, void *, void *);
extern ps2_u128 av1_fn_002dd198(void *, s32);
extern void av1_fn_002a2f48(s32, void *, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void func_001BEEB0(u8 *a0, s32 a1) {
    struct {
        u8 st[16];
        ps2_u128 v;
    } l;
    ps2_u128 q;
    s32 h;
    s32 r;
    s32 one;
    one = 1;
    l.st[0] = one;
    h = av1_fn_002be150(*(s32 *)(a0 + 0xa4), a1, l.st);
    r = av1_fn_002be098(*(s32 *)(a0 + 0xa4), a1);
    if (r == 0 || r != one) {
        l.v = *(ps2_u128 *)(a0 + 0x40);
    } else {
        av1_fn_002dcd88(a0, av1_g_00421d50, l.st + 1);
        q = av1_fn_002dd198(a0, l.st[1]);
        PS2_VU0_QMTC2(vf2, q);
        PS2_VU0_LQC2(vf1, 0x40, a0);
        PS2_VU0_V2(move, xyzw, vf3, vf2);
        PS2_VU0_VBC(add, y, y, vf3, vf0, vf1);
        PS2_VU0_SQC2(vf2, 0x20, (u8 *)&l - 0x10);
        PS2_VU0_SQC2(vf3, 0x20, (u8 *)&l - 0x10);
    }
    av1_fn_002a2f48(h, &l.v, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    l.st[0] = 0;
}
