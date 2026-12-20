#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_00421628;
extern s32 av1_fn_00143df0(s32, s32);
extern u8 av1_g_00420c74;
extern void av1_fn_0033bd40(s32);
extern u8 av1_g_003f0490[];
extern s32 av1_fn_00343040(s32, ...);
extern void av1_fn_0033bfb8(s32, s32);
extern void av1_fn_003463b8(s32);
extern u8 av1_g_00420f28[];
extern void av1_fn_0033bc00(s32, s32, s32);
extern u8 av1_g_00420f20[];
extern void av1_fn_0033c328(s32, s32);
extern void av1_fn_0033c630(s32, s32);
extern void av1_fn_0033b310(s32, s32);
extern u8 av1_g_00420fc8[];
extern u8 av1_g_003f03c8[];
extern u8 av1_g_004210c0[];
extern u8 av1_g_003f0b08[];
extern u8 av1_g_00420f10[];
extern u8 av1_g_003f0a90[];
extern u8 av1_g_003f0af0[];
extern u8 av1_g_003f05d8[];
extern u8 av1_g_003f0b80[];
extern u8 av1_g_003f0578[];
extern u8 av1_g_00420db8[];
extern u8 av1_g_00420fe8[];

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define A(x) PS2_ADDR(x)

void func_00119F30(s32 a0, s32 mode) {
    s32 cur;
    s32 total;
    cur = av1_fn_00143df0(W(av1_g_00421628, 0x51e0), W(W(av1_g_00421628, 0x51e0), 0x44));
    {
        s32 x0 = av1_fn_00143df0(W(av1_g_00421628, 0x51e0), 0);
        s32 x1 = av1_fn_00143df0(W(av1_g_00421628, 0x51e0), 1);
        total = x0 + x1 + av1_fn_00143df0(W(av1_g_00421628, 0x51e0), 2);
    }
    av1_g_00420c74 = 0;
    switch (mode) {
    case 1:
    case 8:
        cur = av1_fn_00143df0(W(av1_g_00421628, 0x51e0), 0);
        {
            s32 dlg = a0 + 0xd2b0;
            av1_fn_0033bd40(dlg);
            av1_fn_0033bfb8(dlg, av1_fn_00343040(A(av1_g_003f0490), cur, total));
            av1_fn_003463b8(a0 + 0xd470);
            av1_fn_0033bc00(dlg, A(av1_g_00420f28), 0x201);
            av1_fn_0033bc00(dlg, A(av1_g_00420f20), 0x80000002);
            av1_fn_0033c328(dlg, 0x201);
            av1_fn_0033c630(dlg, 1);
        }
        break;
    case 2:
        {
            s32 dlg = a0 + 0xd2b0;
            av1_fn_0033bd40(dlg);
            av1_fn_0033b310(dlg, A(av1_g_00420fc8));
            av1_fn_0033bfb8(dlg, A(av1_g_003f03c8));
        }
        break;
    case 3:
        {
            s32 dlg = a0 + 0xd2b0;
            av1_fn_0033bd40(dlg);
            av1_fn_0033c630(dlg, 1);
            av1_fn_0033b310(dlg, A(av1_g_004210c0));
            av1_fn_0033bfb8(dlg, A(av1_g_003f0b08));
            *(u8 *)PS2_PTR(a0 + 0x48000 + 0x1c64) = 0;
            av1_fn_0033bc00(dlg, A(av1_g_00420f20), 0x202);
            av1_fn_0033bc00(dlg, A(av1_g_00420f28), 0x80000002);
            av1_fn_0033c328(dlg, 0x80000002);
        }
        break;
    case 9:
        {
            s32 dlg = a0 + 0xd2b0;
            av1_fn_0033bd40(dlg);
            *(u8 *)PS2_PTR(a0 + 0x48000 + 0x1c64) = 0;
            av1_fn_0033b310(dlg, A(av1_g_00420f10));
            av1_fn_0033bfb8(dlg, A(av1_g_003f0a90));
            av1_fn_0033bc00(dlg, A(av1_g_003f0af0), 0x202);
        }
        break;
    case 4:
    case 5:
        {
            s32 dlg = a0 + 0xd2b0;
            av1_fn_0033bd40(dlg);
            av1_fn_003463b8(a0 + 0xd470);
            av1_fn_0033bfb8(dlg, av1_fn_00343040(A(av1_g_003f05d8), cur, total));
            av1_fn_0033bc00(dlg, A(av1_g_00420f20), 0x80000002);
            av1_fn_0033bc00(dlg, A(av1_g_00420f28), 0x201);
            av1_fn_0033c630(dlg, 1);
            av1_fn_0033c328(dlg, 0x201);
        }
        break;
    case 6:
        {
            s32 dlg = a0 + 0xd2b0;
            av1_fn_0033bd40(dlg);
            av1_fn_0033b310(dlg, A(av1_g_00420f10));
            av1_fn_0033bfb8(dlg, A(av1_g_003f0b80));
        }
        break;
    case 7:
        {
            s32 dlg = a0 + 0xd2b0;
            av1_fn_0033bd40(dlg);
            av1_fn_0033c630(dlg, 1);
            av1_fn_0033b310(dlg, A(av1_g_00420f10));
            av1_fn_0033bfb8(dlg, A(av1_g_003f0578));
            av1_fn_0033b310(dlg, A(av1_g_00420f10));
            av1_fn_0033bfb8(dlg, A(av1_g_003f0578));
            av1_fn_0033bc00(dlg, A(av1_g_00420db8), 0x100);
            av1_fn_0033bc00(dlg, A(av1_g_00420fe8), 0x201);
            av1_fn_0033c328(dlg, 0x201);
        }
        break;
    default:
        av1_fn_003463b8(a0 + 0xd470);
        av1_fn_0033bfb8(a0 + 0xd2b0, av1_fn_00343040(A(av1_g_003f0490), cur, total));
        break;
    }
}
