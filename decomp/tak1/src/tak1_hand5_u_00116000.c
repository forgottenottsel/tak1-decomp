#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010f650(s32 a0);
extern s32 av1_fn_0010f6c0(s32 a0);
extern s32 av1_fn_0010f730(s32 a0);
extern s32 av1_fn_0010f7a0(s32 a0);
extern s32 av1_fn_0010f810(s32 a0);
extern s32 av1_fn_0010f880(s32 a0);
extern s32 av1_fn_00287fe0(s32 a0, s32 a1, f32 f12, f32 f13);
extern s32 av1_fn_0033c3e0(s32 a0);
extern s32 av1_fn_0033b3e0(s32 a0);
extern s32 av1_g_0042a8f8;
extern s32 av1_g_0042a8fc;
extern u8 av1_g_00420c78[];
extern u8 av1_g_00420c88[];

#define W(b, o) (*(s32 *)PS2_PTR((b) + (o)))
#define VC(o, off) PS2_CALLFN(void, (s32), W(W(o, 0x1a0), (off) + 4))((o) + *(s16 *)PS2_PTR(W(o, 0x1a0) + (off)))
#define VC1(o, off, x) PS2_CALLFN(void, (s32, s32), W(W(o, 0x1a0), (off) + 4))((o) + *(s16 *)PS2_PTR(W(o, 0x1a0) + (off)), x)

void func_00116000(s32 a0) {
    s32 o;
    s32 r;
    s32 p1, p3, p2;
    s32 st;
    {
        s32 h = av1_g_0042a8fc;
        if (PS2_CALLFN(s32, (s32, s32), W(W(h, 0), 0x2c))(h + *(s16 *)PS2_PTR(W(h, 0) + 0x28), 0) == 0) return;
    }
    o = 0;
    p1 = a0 + 0xd2b0;
    if (av1_fn_0033b3e0(p1)) o = p1;
    if (av1_fn_0033b3e0(a0 + 0x185f0)) o = a0 + 0x23b30;
    p3 = a0 + 0x3e570;
    if (av1_fn_0033b3e0(p3)) o = p3;
    if (o == 0) return;
    p2 = a0 + 0x23b30;
    st = av1_fn_0033c3e0(p2);
    if (av1_fn_0010f650(-1)) {
        av1_fn_00287fe0(PS2_ADDR(av1_g_00420c88), 0, 1.0f, 2.0f);
        VC(o, 0x398);
    }
    if (av1_fn_0010f6c0(-1)) {
        av1_fn_00287fe0(PS2_ADDR(av1_g_00420c78), 0, 1.0f, 2.0f);
        VC(o, 0x3a0);
    }
    if (av1_fn_0010f730(-1)) VC(o, 0x3a8);
    if (av1_fn_0010f7a0(-1)) VC(o, 0x3b0);
    if (av1_fn_0010f810(-1)) VC(o, 0x3b8);
    if (av1_fn_0010f880(-1)) {
        VC(o, 0x3c0);
        return;
    }
    if (o == p2) {
        s32 h = av1_g_0042a8fc;
        PS2_CALLFN(s32, (s32, s32), W(W(h, 0), 0x2c))(h + *(s16 *)PS2_PTR(W(h, 0) + 0x28), 0);
    }
    {
        s32 h = av1_g_0042a8f8;
        r = PS2_CALLFN(s32, (s32), W(W(h, 8), 0x44))(h + *(s16 *)PS2_PTR(W(h, 8) + 0x40));
    }
    if (r == 1 && W(a0 + 0x48000, 0x1c68) == 0) {
        if (o == p2) {
            VC1(o, 0x488, 0x201);
        } else if (o == p1) {
            VC1(o, 0x488, 0x201);
        } else if (o == p3) {
            VC1(o, 0x488, 0x207);
            VC1(o, 0x488, 0x201);
        }
    }
    W(a0 + 0x48000, 0x1c68) = r;
    if (st != av1_fn_0033c3e0(a0 + 0x23b30)) VC(a0, 0x458);
    if (av1_fn_0010f810(-1)) VC(o, 0x3b8);
}
