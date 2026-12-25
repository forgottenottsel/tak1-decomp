#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))
#define U8AT(p, o) (*(u8 *)PS2_PTR((p) + (o)))

static __inline__ f32 vec_x(ps2_u128 v) {
    f32 x;
    PS2_MMI_W0_F(x, v);
    return x;
}

static __inline__ f32 vec_y(ps2_u128 v) {
    f32 y;
    PS2_MMI_PROT3W_W1_NV(y, v);
    return y;
}

static __inline__ f32 vec_z(ps2_u128 v) {
    f32 z;
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    return z;
}

static __inline__ void set_y(ps2_u128 *v, f32 y) {
    ps2_u128 t = *v;
    PS2_VU0J_SETI_K(y, t, y);
    *v = t;
}

static __inline__ s32 is_equal(f32 a, f32 b) {
    return a == b;
}

static __inline__ s32 is_nonzero(ps2_u128 v) {
    return vec_x(v) != 0.0f || vec_y(v) != 0.0f || vec_z(v) != 0.0f;
}

/* Starts a vertical size change towards scale times the base height, taking the given time; does nothing if already there. */
void func_0032A3B0(s32 self, s32 mode, f32 scale, f32 time, f32 spin) {
    f32 target = scale * vec_y(QAT(self, 0x300));

    if (!(is_equal(vec_y(QAT(self, 0x2f0)), target) & 0xff)) {
        ps2_u128 delta;
        f32 change;
        s32 moving;

        set_y(&QAT(self, 0x330), spin);
        set_y(&QAT(self, 0x310), target);
        moving = is_nonzero(QAT(self, 0x330));
        PS2_VU0J_QMTC2(delta, target);
        PS2_VU0J_VBC(sub, y, x, delta, delta, QAT(self, 0x2f0));
        change = vec_x(delta);
        U8AT(self, 0x27e) = (u8)mode;
        U8AT(self, 0x27c) = (u8)moving;
        U8AT(self, 0x27b) = 1;
        set_y(&QAT(self, 0x320), change / time);
    }
}
