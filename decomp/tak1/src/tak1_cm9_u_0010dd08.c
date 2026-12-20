#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
typedef struct { u8 v; } B1;
extern s32 av1_fn_0010d280(s32 a0);
extern void av1_fn_0010d520(s32 a0, s32 a1);
extern s64 av1_fn_002ad0e8(void);
extern void av1_fn_0034e128(s32 a0);
extern s32 av1_fn_0034ed70(s32 a0, s32 a1, const char *a2, s32 a3, s32 t0, s32 t1, f32 f12, f32 f13);
extern u32 av1_fn_0021ff30(void);
extern void av1_fn_0010e0f0(s32 a0, s32 a1);
extern void av1_fn_002acf70(s32 a0, s32 a1);
extern void av1_fn_0010d9b8(s32 a0);
extern void av1_fn_00227348(s32 a0, s32 a1);
extern void av1_fn_0010db60(s32 a0);
extern void av1_fn_0012da80(s32 a0);
extern void av1_fn_002c3920(void *a0, s32 a1, s32 a2, s32 a3, s32 t0);
extern void av1_fn_003499a8(s32 a0, f32 f12);
extern void av1_fn_0013e068(s32 a0, f32 f12, s32 a1, f32 f13, s32 a2);
extern s32 av1_fn_00108ea8(s32 a0, f32 t);
extern void av1_fn_002aced8(s32 a0, s32 a1);
extern void av1_fn_002dcc98(s32 a0, s32 a1, s32 a2);
extern u8 av1_g_0043f9a0[];
extern u8 av1_g_0010e0f0[];
extern u8 av1_g_004442a8[];
extern s32 av1_gp_0042a8fc;
extern s32 av1_g_0042b988;
extern s32 av1_g_0042820c;
extern s32 av1_g_00421f38;
extern s32 av1_g_00421628;
static __inline__ s32 is1(u8 v) { return v == 1; }
static __inline__ u8 chk(s32 p, s32 o) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + o) == 0) r.v = is1(*(u8 *)PS2_PTR(p + o + 1));
    return r.v;
}
static __inline__ s32 G3C(u8 *g) { return *(s32 *)(g + 0x3c); }
static __inline__ f32 G1C(u8 *g) { return *(f32 *)(g + 0x1c); }
static __inline__ u32 CLR(u32 v, u32 m) { return v & m; }
#define W(o) (*(s32 *)PS2_PTR(a0 + (o)))
#define U(o) (*(u32 *)PS2_PTR(a0 + (o)))
#define F(o) (*(f32 *)PS2_PTR(a0 + (o)))
#define NW(n, o) (*(s32 *)PS2_PTR((n) + (o)))

void func_0010DD08(s32 a0) {
    s32 p;
    s32 n;
    if (((W(0x2c) >> 11) & 1) == 0) return;
    if (W(0x2c) & 0x400) {
        if (av1_fn_0010d280(a0) == 0) return;
    }
    if (G3C(av1_g_0043f9a0) == 0 && (W(0x2c) & 0x10000) == 0) return;
    p = PS2_CALLFN(s32, (s32, s32), *(s32 *)PS2_PTR(*(s32 *)PS2_PTR(av1_gp_0042a8fc) + 0x2c))(
        av1_gp_0042a8fc + *(s16 *)PS2_PTR(*(s32 *)PS2_PTR(av1_gp_0042a8fc) + 0x28), 0);
    if (chk(p, 0xc)) av1_fn_0010d520(a0, 0);
    if (W(0x2c) & 4) {
        if (av1_fn_002ad0e8() != 0) return;
    }
    if (W(0x2c) & 0x4000) {
        W(0x2c) &= 0xffffbfffU;
        if (*(s8 *)PS2_PTR(a0 + 0x68) != 0) {
            av1_fn_0034e128(av1_g_0042b988 + 0xc8);
            if (av1_fn_0034ed70(av1_g_0042b988 + 0xc8, a0 + 0x68, (const char *)av1_g_0010e0f0, 0, a0, 0, 0.0f, 0.0f)) {
                W(0x2c) |= 0x8000;
                W(0x88) = av1_fn_0021ff30() + 3000;
            }
        }
    }
    if (W(0x2c) & 0x8000) {
        if (U(0x88) < av1_fn_0021ff30()) av1_fn_0010e0f0(a0, 0);
        return;
    }
    if (W(0x2c) & 1) {
        av1_fn_002acf70(0, 1);
        W(0x2c) &= 0xfffffffeU;
    }
    if ((W(0x2c) & 0x10000) == 0) {
        if ((W(0x2c) & 0x100) == 0) av1_fn_0010d9b8(a0);
        av1_fn_00227348(av1_g_0042820c + W(0x40) * 0xf0, 0);
        av1_fn_0010db60(a0);
        av1_fn_0012da80(*(s32 *)PS2_PTR(av1_g_00421f38 + 0x38d8));
        av1_fn_002c3920(av1_g_004442a8, 0x800f3, 0, 0, 0);
        av1_fn_003499a8(av1_g_0042b988, *(f32 *)PS2_PTR(av1_g_00421628 + 0xf0) * 0.75f);
        av1_fn_0013e068(av1_g_00421f38, 0.5f, 1, 0.6f, 1);
        W(0x2c) |= 0x10000;
    }
    F(0x1c) += G1C(av1_g_0043f9a0);
    if (F(0x18) < F(0x1c)) F(0x1c) = F(0x18);
    for (n = W(0x38); n != 0; n = NW(n, 4)) NW(n, 0xe4) &= ~0x200;
    for (n = W(0x38); n != 0; n = NW(n, 4)) {
        if ((NW(n, 0xe4) & 0x200) == 0) av1_fn_00108ea8(n, F(0x1c));
    }
    if (!(F(0x1c) >= F(0x18))) return;
    if (W(0x2c) & 2) {
        av1_fn_002aced8(0, 1);
        W(0x2c) = CLR(CLR(W(0x2c), 0xfffffffdU), 0xfffffffbU);
        for (n = W(0x38); n != 0; n = NW(n, 4)) {
            if (NW(n, 0x18) == 2 && NW(n, 0x28) != 0) av1_fn_002dcc98(NW(n, 0x28), -1, 0);
        }
    }
    if (av1_fn_002ad0e8() == 0) av1_fn_0010d520(a0, 1);
}
