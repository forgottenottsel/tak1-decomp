#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 c[8];
} S8_00117e40;

extern s32 av1_fn_001438d0(s32 a0);
extern s32 av1_fn_00143950(s32 a0);
extern s32 av1_fn_00143b30(s32 a0);
extern s32 av1_g_00421628;
extern s32 av1_g_00421f38;
extern s32 av1_g_0042a8f8;
extern s32 av1_g_0042b988;
extern u8 av1_g_001169e0[];
extern u8 av1_g_003f0840[];
extern u8 av1_g_003f0858[];
extern u8 av1_g_00420b48[];
extern u8 av1_g_00421070[];
extern u8 av1_g_00420f80[];
extern void av1_fn_001139b8(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0021f800(s32 a0);
extern void av1_fn_0021f8a0(f32 a0);
extern void av1_fn_0033b0f8(s32 a0, s32 a1, f32 f12);
extern void av1_fn_0033b310(s32 a0, s32 a1);
extern void av1_fn_0033c310(s32 a0, s32 a1, s32 a2);
extern void av1_fn_003404c8(s32 a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_fn_0034df28(s32 a0, f32 f12);
extern void av1_fn_0034e128(s32 a0);

#define W(b, o) (*(s32 *)PS2_PTR((b) + (o)))
#define B(b, o) (*(u8 *)PS2_PTR((b) + (o)))
#define VC(o, off) PS2_CALLFN(void, (s32), W(W(o, 0x1a0), (off) + 4))((o) + *(s16 *)PS2_PTR(W(o, 0x1a0) + (off)))
#define VC1(o, off, x) PS2_CALLFN(void, (s32, s32), W(W(o, 0x1a0), (off) + 4))((o) + *(s16 *)PS2_PTR(W(o, 0x1a0) + (off)), x)
#define VC2(o, off, x, y) \
    PS2_CALLFN(void, (s32, s32, s32), W(W(o, 0x1a0), (off) + 4))((o) + *(s16 *)PS2_PTR(W(o, 0x1a0) + (off)), x, y)
#define VS(o, off, x) \
    PS2_CALLFN(void, (s32, S8_00117e40), W(W(o, 0x1a0), (off) + 4))((o) + *(s16 *)PS2_PTR(W(o, 0x1a0) + (off)), x)
#define GV(h) PS2_CALLFN(s32, (s32, s32), W(W(h, 8), 0x14))((h) + *(s16 *)PS2_PTR(W(h, 8) + 0x10), 0)

void func_00117E40(s32 a0) {
    s32 r;
    if (B(av1_g_00421f38, 0x38d4) == 0) {
        av1_fn_0021f800(0);
        B(av1_g_00421628, 0xfc) = 1;
        VC(a0, 0x388);
        av1_fn_0021f8a0(2.0f);
        {
            s32 h = av1_g_0042a8f8;
            r = GV(h);
        }
        B(av1_g_00421628, 0xfc) = 0;
        if (r == 0) {
            B(av1_g_00421628, 0xb0) = !r;
            av1_fn_00143950(W(av1_g_00421628, 0x51e0));
            r = av1_fn_00143b30(W(av1_g_00421628, 0x51e0));
        }
        if (r != 0) {
            VC1(a0, 0x368, r);
            return;
        }
        {
            f32 z = 0.0f;
            s32 p;
            av1_fn_0033b0f8(a0 + 0x6a30, 0, 0.2f);
            p = a0 + 0x185f0;
            av1_fn_001139b8(p, 0, 1);
            av1_fn_0033b310(p, PS2_ADDR(av1_g_00421070));
            av1_fn_0033c310(a0 + 0x23b30, PS2_ADDR(av1_g_001169e0), a0);
            av1_fn_003404c8(p, z, z, z, z);
            av1_fn_003404c8(a0 + 0x1b750, 1.0f, 1.0f, 1.0f, 1.0f);
            VC(a0, 0x458);
            av1_fn_0034df28(av1_g_0042b988 + 0xc8, z);
            av1_fn_0034e128(av1_g_0042b988 + 0xc8);
        }
        return;
    } else {
        u8 one = 1;
        s32 k;
        s32 s;
        av1_fn_0021f800(0);
        s = PS2_ADDR(av1_g_00420b48);
        B(av1_g_00421628, 0xfc) = one;
        VC2(a0, 0x390, s, PS2_ADDR(av1_g_003f0840));
        av1_fn_0021f8a0(2.0f);
        {
            s32 h = av1_g_0042a8f8;
            r = GV(h);
        }
        B(av1_g_00421628, 0xfc) = 0;
        if (r != 0) {
            VC2(a0, 0x390, s, PS2_ADDR(av1_g_003f0858));
            B(av1_g_00421628, 0xb0) = 0;
            return;
        }
        B(av1_g_00421628, 0xb0) = 1;
        k = av1_fn_00143950(W(av1_g_00421628, 0x51e0));
        if (k == 2) {
            av1_fn_001438d0(W(av1_g_00421628, 0x51e0));
            k = av1_fn_00143b30(W(av1_g_00421628, 0x51e0));
            W(W(av1_g_00421628, 0x51e0), 0x44) = 0;
        }
        if (k != 0) {
            VC2(a0, 0x390, s, PS2_ADDR(av1_g_003f0858));
            return;
        }
        {
            s32 q = W(av1_g_00421628, 0x51e0);
            B(q + W(q, 0x44), 0x4d) = one;
        }
        av1_fn_0033b0f8(a0 + 0x1b0, 0, 0.2f);
        VS(a0, 0x3c0, *(S8_00117e40 *)av1_g_00420f80);
    }
}
