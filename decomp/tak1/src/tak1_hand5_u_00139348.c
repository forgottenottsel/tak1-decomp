#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00422170[];
extern s32 av1_fn_00138790(s32 o, u8 *buf, u8 *name);
extern s32 av1_fn_00274bc0(s32 a0, s32 a1, u8 *a2, s32 a3);
extern void av1_fn_00274de8(s32 a0, s32 a1);
extern u8 av1_g_00422178[];
extern s32 av1_gp_0042820c;
extern s32 av1_fn_002adcb0(s32 a0, s32 a1, s32 a2);
extern s32 av1_fn_002ae118(s32 a0);
extern void av1_fn_00252a00(s32 self, f32 x, f32 y, f32 w, f32 h);
extern s32 av1_g_0042820c;
extern s32 av1_fn_00254e58(s32 a0);
extern void av1_fn_00254df0(s32 idx, s32 key, s32 p0, s32 p1, s32 p2, s32 p3);
extern void av1_fn_00252aa0(s32 p0, s32 a1, s32 a2);
extern void av1_fn_00254868(u16 val);
extern void av1_fn_00254858(void);
extern u8 av1_g_00444350[];
extern u8 av1_g_00420c40[];
extern s32 av1_fn_0028d5c0(s32 a0, u8 *a1, s32 a2, s32 a3);
extern s32 av1_fn_002ae1e8(s32 a0, s32 a1, s32 a2);

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))

s32 func_00139348(s32 o) {
    u8 buf[0x80];
    u16 uv[2];
    s32 r;
    av1_fn_00274bc0(o + 0x14f0, av1_fn_00138790(o, buf, av1_g_00422170), av1_g_00422170, -1);
    av1_fn_00274de8(o + 0x14f0, 0);
    W(o, 0x19dc) = 0;
    av1_fn_00274bc0(o + 0x1760, av1_fn_00138790(o, buf, av1_g_00422178), av1_g_00422178, -1);
    if (W(W(o, 0x21c), 0x10) == 2) {
        r = av1_fn_002adcb0(av1_gp_0042820c, 0, 0);
        W(o, 0x240) = r;
        av1_fn_00252a00(av1_fn_002ae118(r) + 0x10, 0.0f, 0.0f, 1.0f, 0.5f);
        r = av1_fn_002adcb0(av1_g_0042820c + 0xf0, 0, 0);
        W(o, 0x244) = r;
        av1_fn_00252a00(av1_fn_002ae118(r) + 0x10, 0.0f, 0.5f, 1.0f, 0.5f);
        W(o, 0x248) = 2;
        W(W(o, 0x21c), 0x18) = 2;
    } else {
        W(o, 0x240) = av1_fn_002adcb0(av1_gp_0042820c, 0, 0);
        W(o, 0x248) = 1;
        W(W(o, 0x21c), 0x18) = 1;
        if (W(W(o, 0x21c), 4) == 0xb) {
            s32 k = av1_fn_00254e58(2);
            W(o, 0x1acc) = k;
            if (k) {
                av1_fn_00254df0(2, k, o + 0x1ac8, PS2_ADDR(&uv[0]), PS2_ADDR(&uv[1]), 0);
                r = av1_fn_002adcb0(av1_g_0042820c + 0xf0, 1, *(u16 *)PS2_PTR(o + 0x1ac8));
                W(o, 0x244) = r;
                av1_fn_00252aa0(av1_fn_002ae118(r) + 0x10, uv[0], uv[1]);
                av1_fn_00254868(*(u16 *)PS2_PTR(o + 0x1ac8));
                W(o, 0x248) = 2;
                W(W(o, 0x21c), 0x18) = 2;
            } else {
                av1_fn_00254858();
            }
        }
    }
    {
        u8 *h = av1_g_00444350;
        s32 a = av1_fn_0028d5c0(0x68, av1_g_00420c40, *(s32 *)(h + 0x10), 0);
        s32 b = av1_fn_0028d5c0(0x69, av1_g_00420c40, *(s32 *)(h + 0x10), 0);
        av1_fn_002ae1e8(a, b, 0);
    }
    return 1;
}
