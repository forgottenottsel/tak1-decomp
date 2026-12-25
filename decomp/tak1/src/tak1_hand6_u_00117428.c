#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001413c0(s32 mgr);
extern s32 av1_fn_00141438(s32 mgr);
extern s32 av1_fn_00143d18(s32 mgr);
extern s32 av1_fn_00287fe0(const char *name, s32 a1, f32 vol, f32 pan);
extern s32 av1_fn_0033bfb8(s32 a0, s32 text);
extern s32 av1_fn_0033c3e0(s32 a0);
extern s32 av1_fn_0033c428(s32 a0);
extern s32 av1_fn_00345170(s32 a0);
extern s32 av1_g_00421628;
extern s32 av1_g_00421f38;
extern s32 av1_g_0042a8f8;
extern u8 av1_g_0012ac70[];
extern u8 av1_g_003f06f0[];
extern u8 av1_g_00420e88[];
extern u8 av1_g_00420f20[];
extern u8 av1_g_00420f28[];
extern u8 av1_g_00420ff8[];
extern u8 av1_g_00421008[];
extern u8 av1_g_00421018[];
extern u8 av1_g_00434930[];
extern s32 av1_fn_00343040(const char *fmt, ...);
extern void av1_fn_00138808(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0013fff0(s32 a0);
extern void av1_fn_00143928(s32 a0, s32 a1);
extern void av1_fn_0021f948(void);
extern void av1_fn_0033b0f8(s32 a0, s32 a1, f32 t);

#define S32AT(o, off) (*(s32 *)PS2_PTR((o) + (off)))
#define U8AT(o, off) (*(u8 *)PS2_PTR((o) + (off)))
#define VFN(vt, off) S32AT(vt, (off) + 4)
#define VDELTA(vt, off) (*(s16 *)PS2_PTR((vt) + (off)))
#define MGR S32AT(av1_g_00421628, 0x51e0)
#define STR(g) ((const char *)(g))

static __inline__ void set_flag15_(u8 *p, u8 on) { p[0x15] = on; }

void func_00117428(s32 o) {
    s32 max = av1_fn_0033c3e0(o + 0x23b30) - 0x210;
    s32 cur = av1_fn_00143d18(MGR);
    if (U8AT(av1_g_00421f38, 0x38d5) && !(cur + 1 < max)) av1_fn_0033b0f8(o + 0x185f0, 0, 0.2f);
    switch (av1_fn_0033c428(o + 0x23b30)) {
    case 0x210:
        S32AT(MGR, 0x44) = 0;
        break;
    case 0x211:
        S32AT(MGR, 0x44) = 1;
        break;
    case 0x212:
        S32AT(MGR, 0x44) = 2;
        break;
    }
    U8AT(MGR, 0x4c) = 1;
    av1_fn_00143928(MGR, S32AT(MGR, 0x44));
    if (av1_fn_00141438(MGR)) {
        s32 g = av1_g_00421f38;
        if (U8AT(g, 0x38d5) && !(cur + 1 < max)) {
            S32AT(av1_g_00421628, 0xec) = 2;
            av1_fn_00138808(g, -1, 0);
        }
    } else if (U8AT(av1_g_00421f38, 0x38d5)) {
        s32 obj = S32AT(av1_g_00421f38, 0x38d8);
        s32 e = S32AT(obj, 0x1a0) + 0x378;
        s32 self = obj + *(s16 *)PS2_PTR(e);
        s32 str = av1_fn_00343040(STR(av1_g_00420ff8), S32AT(MGR, 0x44) + 1);
        PS2_CALLFN(void, (s32, s32, s32, s32, s32, s32, s32, s32, s32), S32AT(e, 4))
        (self, str, PS2_ADDR(av1_g_003f06f0), PS2_ADDR(av1_g_00420f20), PS2_ADDR(av1_g_00420f28),
         0x128, 0x129, PS2_ADDR(av1_g_0012ac70), 0);
    } else {
        s32 r;
        av1_fn_00287fe0(STR(av1_g_00420e88), 0, 1.0f, 0.0f);
        av1_fn_0033b0f8(o + 0x185f0, 0, 0.2f);
        set_flag15_(av1_g_00434930, 0);
        r = av1_fn_001413c0(MGR);
        if (r == 0) {
            s32 m = av1_g_0042a8f8;
            r = PS2_CALLFN(s32, (s32, s32), VFN(S32AT(m, 8), 0x10))(m + VDELTA(S32AT(m, 8), 0x10), r);
        }
        if (r == 0) {
            set_flag15_(av1_g_00434930, 1);
            av1_fn_0013fff0(av1_g_00421f38);
        } else {
            PS2_CALLFN(void, (s32, s32), VFN(S32AT(o, 0x1a0), 0x368))(o + VDELTA(S32AT(o, 0x1a0), 0x368), r);
            av1_fn_0033bfb8(o + 0xd2b0,
                            av1_fn_00343040(STR(av1_g_00421008), STR(av1_g_00421018), av1_fn_00345170(o + 0x133b0)));
        }
    }
    av1_fn_0021f948();
}
