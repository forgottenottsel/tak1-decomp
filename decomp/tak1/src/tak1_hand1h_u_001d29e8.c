#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001c2b28(f32, f32);
extern f32 av1_fn_001c2b08(f32, f32);
extern void av1_fn_001c2a50(s32, s32, s32);
extern s32 av1_fn_001c2978(s32, s32);
extern void av1_fn_001c2a80(s32, s32, s32);
extern f32 av1_gp_0042b840;
extern f32 av1_gp_0042b844;
extern f32 av1_gp_0042b860;

#define W(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define B(p, o) (*(u8 *)PS2_PTR((p) + (o)))

static __inline__ f32 wrap_001D29E8(f32 a) {
    if (a > 1000.0f || a < -1000.0f) {
        a = 0.0f;
    }
    while (a < -av1_gp_0042b840) {
        a += av1_gp_0042b844;
    }
    while (a > av1_gp_0042b840) {
        a -= av1_gp_0042b844;
    }
    return a;
}

void func_001D29E8(s32 a0, f32 x, f32 y) {
    f32 ang;
    f32 buf[2];
    av1_fn_001c2b28(x, y);
    ang = av1_fn_001c2b08(x, y);
    av1_fn_001c2a50(W(W(a0, 0), 0x330), a0 + 0xfc0, a0 + 0xfc4);
    W(a0, 0xfc8) = 0;
    if (av1_fn_001c2978(W(W(a0, 0), 0x330), 0x10) != 0) {
        F(a0, 0xfc8) -= 1.0f;
    }
    if (av1_fn_001c2978(W(W(a0, 0), 0x330), 0x11) != 0) {
        F(a0, 0xfc8) += 1.0f;
    }
    av1_fn_001c2a80(W(W(a0, 0), 0x330), PS2_ADDR(&buf[0]), PS2_ADDR(&buf[1]));
    F(a0, 0xfc8) += buf[0];
    F(a0, 0xf84) = -wrap_001D29E8(ang);
    if (B(a0, 0xf50) != 0) {
        F(a0, 0xf88) = -x * F(a0, 0x1040);
    } else {
        W(a0, 0xf88) = 0;
    }
    F(a0, 0x1044) = F(a0, 0xfc0);
    if (F(a0, 0xfc0) == 0.0f || B(a0, 0xf50) == 0) {
        F(a0, 0x1040) = av1_gp_0042b860 * 60.0f;
    }
}
