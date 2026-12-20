#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_002a0640(void);
extern u32 av1_g_0043f9ac[];
extern f32 av1_gp_00429a98;
extern void av1_fn_002903b0(s32 a0, s32 a1);
typedef struct { u8 v; } B1;
typedef struct { u32 n0; u32 n4; u8 pad8[0xc]; s32 a14; s32 a18; } P290278;
static __inline__ s32 nz(s32 v) { return v != 0; }
static __inline__ u8 act(s32 p) {
    B1 r;
    r.v = 0;
    if (*(u8 *)PS2_PTR(p + 0x2c) != 0) r.v = nz(*(u8 *)PS2_PTR(p + 0x34));
    return r.v;
}

static __inline__ s32 at(s32 base, s32 off) { return *(s32 *)PS2_PTR(base + off); }
void func_00290278(s32 a0) {
    u32 i;
    s32 e;
    if (!act(a0)) return;
    av1_fn_002a0640();
    av1_gp_00429a98 += (f32)av1_g_0043f9ac[0] * 0.001f;
    for (i = 0; i < ((P290278 *)PS2_PTR(a0))->n0; i++) {
        e = *(s32 *)PS2_PTR(i * 4 + *(s32 *)PS2_PTR(a0 + 0x14));
        if (*(s32 *)PS2_PTR(e + 0x4c) == 0) av1_fn_002903b0(a0, e);
    }
    for (i = 0; i < ((P290278 *)PS2_PTR(a0))->n4; i++) {
        e = at(*(s32 *)PS2_PTR(a0 + 0x18), i * 4);
        if (*(s32 *)PS2_PTR(e + 0x4c) == 0) av1_fn_002903b0(a0, e);
    }
}
