#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_00349948(s32);
extern s32 av1_gp_0042b988;
extern f32 av1_fn_003499a0(s32);
extern s32 av1_fn_00349910(s32, f32);
extern void av1_fn_00349968(s32, f32);
extern void av1_fn_003499a8(s32, f32);

#define F(p, o) (*(f32 *)PS2_PTR((p) + (o)))

void func_00137D10(s32 a0, f32 d) {
    s32 hx = 0;
    s32 hy = 0;
    f32 y;
    f32 x;
    f32 vy;
    f32 vx;
    if (*(u8 *)PS2_PTR(a0 + 0x224) == 0) {
        return;
    }
    y = av1_fn_00349948(av1_gp_0042b988);
    x = av1_fn_003499a0(av1_gp_0042b988);
    vy = F(a0, 0x22c);
    vx = F(a0, 0x228);
    y += vy * d;
    x += vx * d;
    if (vy <= 0.0f && vx <= 0.0f) {
        if (y <= F(a0, 0x238)) {
            F(a0, 0x22c) = 0.0f;
            y = F(a0, 0x238);
            hy = 1;
        }
        if (x <= F(a0, 0x23c)) {
            x = F(a0, 0x23c);
            F(a0, 0x228) = 0.0f;
            hx = 1;
        }
    } else {
        if (F(a0, 0x238) <= y) {
            F(a0, 0x22c) = 0.0f;
            y = F(a0, 0x238);
            hy = 1;
        }
        if (F(a0, 0x23c) <= x) {
            F(a0, 0x228) = 0.0f;
            x = F(a0, 0x23c);
            hx = 1;
        }
    }
    av1_fn_00349910(av1_gp_0042b988, y);
    av1_fn_00349968(av1_gp_0042b988, x);
    av1_fn_003499a8(av1_gp_0042b988, y * 0.75f);
    if (hx && hy) {
        *(u8 *)PS2_PTR(a0 + 0x224) = 0;
    }
}
