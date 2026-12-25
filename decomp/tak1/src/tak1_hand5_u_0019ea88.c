#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void av1_fn_0032d418(s32 a0);
extern f32 av1_g_0043f9bc[];
extern void av1_fn_002271f8(s32 p0, f32 f0);
extern s32 av1_gp_0042820c;
extern s32 av1_g_0042820c;
extern s32 av1_fn_00226b80(s32 a0, s32 a1);
extern void av1_fn_001ae080(s32 a0);
extern s32 av1_fn_00226b30(s32 a0, s32 a1);
extern s32 av1_gp_00421f38;
extern void av1_fn_00136e80(s32 a0, u32 a1);
extern void av1_fn_002dc8b8(s32 self, f32 dt);
extern void av1_fn_0019e6a0(s32 a0);
extern void av1_fn_0019d888(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0019de60(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0019e6f8(s32 a0, s32 a1);

#define F(o) (*(f32 *)PS2_PTR(a0 + (o)))
#define B(o) (*(u8 *)PS2_PTR(a0 + (o)))
#define W(o) (*(s32 *)PS2_PTR(a0 + (o)))

void func_0019EA88(s32 a0) {
    f32 f;
    f32 n;
    s32 fl;
    av1_fn_0032d418(a0);
    if (B(0x286) == 0) return;
    f = F(0x594);
    if (0.0f < f) {
        n = f - av1_g_0043f9bc[0];
        F(0x594) = n;
        if (n <= 0.0f) {
            s32 s;
            F(0x594) = 0.0f;
            av1_fn_002271f8(av1_gp_0042820c, 1.0f);
            s = av1_gp_0042820c;
            if (W(0x598) == 10) {
                av1_fn_001ae080(av1_fn_00226b80(av1_g_0042820c + 0x74, 10));
                s = av1_g_0042820c;
            }
            if (av1_fn_00226b30(s + 0x74, W(0x598)) != 0) {
                f32 *p = (f32 *)PS2_PTR(s + 0x50);
                f32 *d = (f32 *)PS2_PTR(s + 0xb0);
                *(f32 *)PS2_PTR(s + 0x90) = *(f32 *)PS2_PTR(s + 0x8c);
                *(ps2_u128 *)PS2_PTR(s + 0xa0) = *(ps2_u128 *)PS2_PTR(s + 0x40);
                d[0] = p[0];
                d[1] = p[1];
                d[2] = p[2];
                d[3] = p[3];
                d[4] = p[4];
                d[5] = p[5];
                d[6] = p[6];
                d[7] = p[7];
                d[8] = p[8];
            }
            av1_fn_00136e80(av1_gp_00421f38, 1);
            if (W(0x5ac) & 2) av1_fn_002dc8b8(a0, 0.0f);
        }
    }
    f = F(0x564);
    if (0.0f < f) {
        n = f - av1_g_0043f9bc[0];
        F(0x564) = n;
        if (n <= 0.0f) {
            av1_fn_0019e6a0(a0);
            F(0x564) = 0.0f;
            if (B(0x5a2) != 0) F(0x594) = F(0x590);
        }
    }
    fl = W(0x5ac);
    if (!(fl & 0x40)) return;
    if (!(fl & 0x20000)) {
        B(0x5a4) = 0;
        if (fl & 0x80) av1_fn_0019d888(a0, B(0x5a3) == 0, 1);
        if (B(0x5a4) == 0 && (W(0x5ac) & 0x100)) av1_fn_0019de60(a0, B(0x5a3) == 0, 1);
        if (B(0x5a3) == 0) return;
        if (B(0x5a4) != 0) return;
    } else {
        if (fl & 0x80) av1_fn_0019d888(a0, 1, 0);
        if (W(0x5ac) & 0x100) av1_fn_0019de60(a0, 1, 0);
        if (B(0x5a3) == 0) return;
        if (*(s32 *)PS2_PTR(W(0x5b4)) != 0) return;
    }
    av1_fn_0019e6f8(a0, 1);
    B(0x5a3) = 0;
}
