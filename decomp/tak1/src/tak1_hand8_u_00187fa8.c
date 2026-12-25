#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c6a0;
extern s32 av1_gp_0042ad64;
extern s32 av1_fn_00310e00(s32 self, s32 other, s32 contact, s32 info);
extern s32 av1_fn_00366510(s32 contact, ps2_u128 *point, ps2_u128 *normal);
extern void av1_fn_00366fc8(s32 contact, ps2_u128 point, ps2_u128 normal, f32 *depth_a, f32 *depth_b);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define U8AT(p, o) (*(u8 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

static __inline__ void vec_add(ps2_u128 *v, ps2_u128 offset) {
    ps2_u128 sum = *v;
    PS2_VU0J_V3(add, xyzw, sum, sum, offset);
    *v = sum;
}

/* Handles a contact: pushes the object out along the normal, and marks it grounded when that moves it up. */
s32 func_00187FA8(s32 self, s32 other, s32 contact, s32 info) {
    ps2_u128 point;
    ps2_u128 normal;
    f32 depth_a;
    f32 depth_b;

    if ((S32AT(other, 0x10) & av1_g_0042c6a0) && S32AT(self, 0x7c8) != 3 && av1_fn_00366510(contact, &point, &normal)) {
        ps2_u128 push;
        ps2_u128 depth;
        f32 rise;

        av1_fn_00366fc8(contact, point, normal, &depth_a, &depth_b);
        if (S32AT(contact, 0x24) == self) {
            ps2_u128 flipped;
            PS2_VU0J_V3_VF0(sub, xyzw, flipped, normal);
            normal = flipped;
        }
        PS2_VU0J_QMTC2(depth, depth_a + depth_b);
        PS2_VU0J_VBC(mul, x, xyzw, push, normal, depth);
        vec_add(&QAT(self, 0x40), push);
        vec_add(&QAT(self, 0x2a0), push);
        PS2_MMI_PROT3W_W1_NV(rise, push);
        if (rise > 0.0f) {
            U8AT(self, 0x568) = 0;
            S32AT(S32AT(self, 0xa4), 0x104) &= ~0x1000000;
        }
        return av1_gp_0042ad64;
    }
    return av1_fn_00310e00(self, other, contact, info);
}
