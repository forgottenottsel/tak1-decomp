#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0030ba78(s32 cfg, const char *key, const char *alt);
extern s32 av1_fn_001840b0(s32 name);
extern u8 av1_fn_00184140(s32 s);
extern s32 av1_fn_002a1498(s32 list, s32 name);
extern s32 av1_fn_0030ba50(s32 cfg, const char *key, const char *alt);
extern s32 av1_fn_0030baa0(s32 cfg, const char *key, const char *alt);
extern void av1_fn_0030ba38(s32 cfg, s32 a, s32 b);
extern void av1_fn_0030ba40(s32 cfg);
extern void av1_fn_0030ba48(s32 cfg, const char *section);
extern f32 av1_g_003e28d0[];
extern f32 av1_g_003e28f8[];
extern f32 av1_g_003e2920[];
extern f32 av1_g_003e2938[];
extern f32 av1_g_003e2950[];
extern f32 av1_g_003e2968[];
extern f32 av1_g_003e2980[];
extern f32 av1_g_003e2998[];
extern u8 av1_g_003f9818[];
extern u8 av1_g_003f9830[];
extern u8 av1_g_003f9848[];
extern u8 av1_g_003f9860[];
extern u8 av1_g_003f9878[];
extern u8 av1_g_003f9890[];
extern u8 av1_g_003f98a8[];
extern u8 av1_g_003f98c0[];
extern u8 av1_g_003f98d8[];
extern u8 av1_g_003f98f0[];
extern u8 av1_g_003f9908[];
extern u8 av1_g_003f9920[];
extern u8 av1_g_003f9938[];
extern u8 av1_g_003f9950[];
extern u8 av1_g_00424590[];
extern u8 av1_g_004245a0[];
extern u8 av1_g_004245b0[];
extern u8 av1_g_004245b8[];
extern u8 av1_g_004245c0[];
extern u8 av1_g_004245d0[];
extern u8 av1_g_0042cf10[];
extern u8 av1_g_00444290[];

#define F32AT(o, off) (*(f32 *)PS2_PTR((o) + (off)))
#define S32AT(o, off) (*(s32 *)PS2_PTR((o) + (off)))
#define U8AT(o, off) (*(u8 *)PS2_PTR((o) + (off)))
#define STR(g) ((const char *)(g))
#define BYARM(t, o, l) h2arm((t), (o), (l))

static inline f32 h2arm(f32 *t, s32 o, s32 l) {
    s32 off = l * 8;
    if (U8AT(o, 0x809)) off += 4;
    return *(f32 *)((u8 *)t + off);
}

void func_001842D0(s32 o, s32 level) {
    f32 lo;
    S32AT(o, 0x7c8) = level;
    if (U8AT(o, 0x28a) != 0) {
        s32 cfg = PS2_ADDR(av1_g_0042cf10);
        s32 v;
        av1_fn_0030ba38(cfg, S32AT(o, 0x220), S32AT(o, 0x21c));
        av1_fn_0030ba40(cfg);
        av1_fn_0030ba48(cfg, STR(av1_g_00424590));
        S32AT(o, 0x830) = av1_fn_0030baa0(cfg, STR(av1_g_003f9818), STR(av1_g_003f9830));
        F32AT(o, 0x7b8) = av1_fn_0030ba78(cfg, STR(av1_g_003f9848), STR(av1_g_003f9860));
        F32AT(o, 0x7bc) = av1_fn_0030ba78(cfg, STR(av1_g_003f9878), STR(av1_g_003f9890));
        F32AT(o, 0x7b4) = av1_fn_0030ba78(cfg, STR(av1_g_003f98a8), STR(av1_g_003f98c0));
        S32AT(o, 0x7c4) = av1_fn_0030ba50(cfg, STR(av1_g_003f98d8), STR(av1_g_003f98f0));
        v = av1_fn_0030ba50(cfg, STR(av1_g_003f9908), STR(av1_g_003f9920));
        if (S32AT(o, 0x7c8) == -1) S32AT(o, 0x7c8) = v;
        S32AT(o, 0x838) = av1_fn_001840b0(av1_fn_0030baa0(cfg, STR(av1_g_004245a0), STR(av1_g_004245a0)));
        U8AT(o, 0x809) = av1_fn_00184140(av1_fn_0030baa0(cfg, STR(av1_g_004245b0), STR(av1_g_004245b0)));
        U8AT(o, 0x80a) = av1_fn_00184140(av1_fn_0030baa0(cfg, STR(av1_g_004245b8), STR(av1_g_004245b8)));
        U8AT(o, 0x812) = av1_fn_00184140(av1_fn_0030baa0(cfg, STR(av1_g_004245c0), STR(av1_g_004245c0)));
        U8AT(o, 0x813) = av1_fn_00184140(av1_fn_0030baa0(cfg, STR(av1_g_004245d0), STR(av1_g_004245d0)));
        F32AT(o, 0x818) = av1_fn_0030ba78(cfg, STR(av1_g_003f9938), STR(av1_g_003f9950));
        S32AT(o, 0x834) = av1_fn_002a1498(PS2_ADDR(av1_g_00444290), S32AT(o, 0x830));
        S32AT(o, 0x830) = 0;
    } else {
        s32 l;
        if (level == -1) S32AT(o, 0x7c8) = 0;
        l = S32AT(o, 0x7c8);
        F32AT(o, 0x7b0) = BYARM(av1_g_003e28d0, o, l);
        F32AT(o, 0x7b4) = BYARM(av1_g_003e28f8, o, l);
        F32AT(o, 0x7b8) = av1_g_003e2920[l];
        F32AT(o, 0x7bc) = av1_g_003e2938[l];
        F32AT(o, 0x7c0) = av1_g_003e2950[l];
        F32AT(o, 0x820) = av1_g_003e2968[l];
        F32AT(o, 0x824) = av1_g_003e2980[l];
        F32AT(o, 0x828) = av1_g_003e2998[l];
        S32AT(o, 0x7c4) = 10;
        F32AT(o, 0x818) = 15.0f;
        U8AT(o, 0x813) = 0;
    }
    F32AT(o, 0x880) = 0.0f;
    F32AT(o, 0x884) = 0.4f;
    F32AT(o, 0x88c) = 2.0f;
    S32AT(o, 0x888) = 10;
    lo = F32AT(o, 0x880);
    if (F32AT(o, 0x7b0) < lo)
        F32AT(o, 0x7b0) = BYARM(av1_g_003e28d0, o, S32AT(o, 0x7c8));
    if (F32AT(o, 0x7b4) < lo)
        F32AT(o, 0x7b4) = BYARM(av1_g_003e28f8, o, S32AT(o, 0x7c8));
    if (F32AT(o, 0x7b8) < lo || 100.0f < F32AT(o, 0x7b8))
        F32AT(o, 0x7b8) = av1_g_003e2920[S32AT(o, 0x7c8)];
    if (F32AT(o, 0x7bc) < 0.0f) F32AT(o, 0x7bc) = av1_g_003e2938[S32AT(o, 0x7c8)];
    F32AT(o, 0x7c0) = av1_g_003e2950[S32AT(o, 0x7c8)];
    if (F32AT(o, 0x820) < 0.0f) F32AT(o, 0x820) = av1_g_003e2968[S32AT(o, 0x7c8)];
    if (F32AT(o, 0x824) < 0.0f) F32AT(o, 0x824) = av1_g_003e2980[S32AT(o, 0x7c8)];
    F32AT(o, 0x828) = av1_g_003e2998[S32AT(o, 0x7c8)];
    if (F32AT(o, 0x818) < 0.0f) F32AT(o, 0x818) = 15.0f;
    if (S32AT(o, 0x7c4) < 0) S32AT(o, 0x7c4) = 10;
}
