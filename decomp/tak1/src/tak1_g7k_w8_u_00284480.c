#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void func_002845A0(s32 *a0, s32 *a1, f32 *a2, f32 f0, f32 f1);
extern void func_00284620(u8 *obj, s32 x, s32 y, f32 val);

void func_00284480(u8 *a0, void *a1, f32 a2) {
    s32 ix0, ix1, iy0, iy1;
    f32 fx, fy;
    f32 x_in, y_in;
    ps2_u128 q;
    f32 u, v;
    f32 inv_u, inv_v;
    f32 half;

    q = PS2_LQ(a1);
    PS2_MMI_W0_F(x_in, q);
    func_002845A0(&ix0, &ix1, &fx, x_in, *(f32 *)(a0 + 0xa8));

    q = PS2_LQ(a1);
    PS2_MMI_PROT3W_W1_NV(y_in, q);
    func_002845A0(&iy0, &iy1, &fy, y_in, *(f32 *)(a0 + 0xac));

    u = fx;
    v = fy;
    inv_u = 1.0f - u;
    inv_v = 1.0f - v;
    half = a2 * 0.5f;

    func_00284620(a0, ix0, iy0, (inv_u + inv_v) * half);
    func_00284620(a0, ix1, iy0, (u + inv_v) * half);
    func_00284620(a0, ix0, iy1, (inv_u + v) * half);
    func_00284620(a0, ix1, iy1, (u + v) * half);
}
