#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_0042c804[];
extern s32 av1_g_0042c800[];
extern s32 av1_gp_0042c820;
extern s32 av1_g_0042c824[];
extern void av1_fn_0018fcc0(s32 a0, s32 a1);
extern u8 av1_fn_0018f7a0(s32 a0, s32 a1, s32 a2, void *a3);
extern void av1_fn_00311128(s32 a0, s32 a1, s32 a2);
extern void av1_fn_0018f428(s32 a0, s32 a1);
typedef struct { u8 v; } B1;
static __inline__ s32 le0(s32 v) { return v < 1; }
static __inline__ u8 dead(s32 p) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 0xad) != 0) r.v = le0(*(s32 *)PS2_PTR(p + 0xb0));
    return r.v;
}
static __inline__ ps2_u128 up(void) {
    ps2_u128 q;
    f32 x = 0.0f;
    f32 one = 1.0f;
    PS2_MMI_PEXTLW_NV(q, x, x);
    PS2_MMI_PEXTLW_NV(q, one, q);
    return q;
}

void func_0018F620(s32 a0, s32 a1, s32 a2) {
    s32 m;
    s32 o;
    ps2_u128 v;
    if (0.0f < *(f32 *)PS2_PTR(a0 + 0x6c0)) return;
    m = *(s32 *)PS2_PTR(a1);
    if ((m & av1_g_0042c804[0]) != av1_g_0042c800[0]) return;
    if (dead(a0)) return;
    if (*(u16 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0xa4) + 2) & 1) return;
    if (*(u8 *)PS2_PTR(a0 + 0x660) != 0) return;
    if (!(*(s32 *)PS2_PTR(*(s32 *)PS2_PTR(a0 + 0x65c) + 8) & 0x40)) {
        if (a1 != 0 && (m & av1_g_0042c824[0]) == av1_gp_0042c820) {
            s32 t = *(s32 *)PS2_PTR(a1 + 0x268);
            if (t == 0x34 || t == 0x54) {
                av1_fn_0018fcc0(a0, 1);
                return;
            }
        }
    }
    o = *(s32 *)PS2_PTR(a0 + 0x698);
    if (o != 0 && a1 == o) return;
    v = up();
    { B1 r; r.v = av1_fn_0018f7a0(a0, a1, a0 + 0x40, &v) ^ 1; if (r.v) return; }
    av1_fn_00311128(a0, a1, a2);
    av1_fn_0018f428(a0, a1);
}
