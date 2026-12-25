#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 ctx, s32 idx);
extern s32 av1_g_0042820c;
extern u8 av1_g_004442a8[];
extern void av1_fn_002273c0(s32 a0, ps2_u128 pos, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16);
extern void av1_fn_002c3920(s32 d, u32 msg, s32 data, s32 ctx, s32 t0);

typedef struct {
    ps2_u128 pos;
    f32 mid;
    f32 full;
    f32 extra;
    u8 on;
} H2Msg;

void func_00160A60(s32 ctx, s32 idx) {
    H2Msg m;
    ps2_u128 v;
    f32 f;
#if !defined(__mips__)
    m.pos = PS2_U128_ZERO;
#endif
    f = av1_fn_002be0f8(ctx, idx);
    v = m.pos;
    PS2_VU0J_SETI_K(x, v, f);
    m.pos = v;
    f = av1_fn_002be0f8(ctx, idx);
    v = m.pos;
    PS2_VU0J_SETI_K(y, v, f);
    m.pos = v;
    f = av1_fn_002be0f8(ctx, idx);
    v = m.pos;
    PS2_VU0J_SETI_K(z, v, f);
    m.pos = v;
    f = av1_fn_002be0f8(ctx, idx);
    m.full = f;
    m.mid = f * 0.5f;
    m.extra = av1_fn_002be0f8(ctx, idx);
    m.on = 1;
    av1_fn_002c3920(PS2_ADDR(av1_g_004442a8), 0x30016, PS2_ADDR(&m), ctx, 0);
    av1_fn_002273c0(av1_g_0042820c, m.pos, 0.75f, 0.2f, 20.0f, 3.0f, 15.0f);
}
