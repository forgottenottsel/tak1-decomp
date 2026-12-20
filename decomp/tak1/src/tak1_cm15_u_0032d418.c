#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern f32 av1_g_0043f9bc[];
extern void av1_fn_002f19e0(s32 a0, s32 a1);
extern s32 av1_fn_002f1a00(s32 a0, s32 a1);
extern s32 av1_g_00429fc4;
extern s32 av1_gp_0042ad84;
extern s32 av1_fn_002eeae0(s32 a0);
extern void av1_fn_002b88a8(s32 a0, s32 a1, u16 a2);
extern void av1_fn_0032ee80(s32 a0);

void func_0032D418(s32 a0) {
    s32 vt;
    s32 v;
    s32 h = 0;
    v = PS2_CALLFN(s32, (s32, ps2_u128), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_00429fc4) + 0xc))(av1_g_00429fc4 + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR(av1_g_00429fc4) + 0x8),
                                                                 *(ps2_u128 *)PS2_PTR(a0 + 0x40));
    *(s32 *)PS2_PTR(a0 + 0x484) = v;
    if (*(u8 *)PS2_PTR(a0 + 0x284) != 0 || !(*(s32 *)PS2_PTR(a0 + 0x488) < v) || av1_fn_002eeae0(a0) == 0) h = 1;
    { u8 b = h;
    if (*(u8 *)PS2_PTR(a0 + 0x285) == 0) {
        *(u8 *)PS2_PTR(a0 + 0x286) = b;
        av1_fn_0032ee80(a0);
    } }
    if (*(u8 *)PS2_PTR(a0 + 0x286) == 0 && *(u8 *)PS2_PTR(a0 + 0x285) == 0) {
        vt = *(s32 *)PS2_PTR(a0 + 0x30);
        PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(vt + 0x194))(a0 + *(s16 *)PS2_PTR(vt + 0x190));
    }
    if ((*(u8 *)PS2_PTR(a0 + 0x286) ^ *(u8 *)PS2_PTR(a0 + 0x287)) != 0) {
        if (*(u8 *)PS2_PTR(a0 + 0x286) != 0) {
            av1_fn_002f19e0(av1_gp_0042ad84, a0);
            *(u8 *)PS2_PTR(a0 + 0x287) = 1;
        } else {
            av1_fn_002f1a00(av1_gp_0042ad84, a0);
            *(u8 *)PS2_PTR(a0 + 0x287) = 0;
        }
    }
    if (*(u8 *)PS2_PTR(a0 + 0x286) != 0) {
        s32 q = *(s32 *)PS2_PTR(a0 + 0xa4);
        if (*(s32 *)PS2_PTR(q + 0xfc) != 0) av1_fn_002b88a8(q, 3, (u16)(s32)(av1_g_0043f9bc[0] * 300.0f + 0.5f));
        *(u8 *)PS2_PTR(a0 + 0x289) = 0;
    }
}
