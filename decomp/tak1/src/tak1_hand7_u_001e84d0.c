#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define W_1e84d0(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define Q_1e84d0(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

typedef union { f32 f; u32 u; } FloatBits_1e84d0;

static __inline__ u32 fexp_1e84d0(f32 x) {
    FloatBits_1e84d0 b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ u8 divbad_1e84d0(f32 n, f32 d) {
    u32 e = fexp_1e84d0(d);
    if (e != 0) return !(fexp_1e84d0(n) < e + 0x7f);
    return 1;
}

static __inline__ ps2_u128 splat_1e84d0(f32 s) {
    ps2_u128 r;
    PS2_VU0J_QMTC2(r, s);
    return r;
}

static __inline__ ps2_u128 mulx_1e84d0(ps2_u128 s, ps2_u128 v) {
    ps2_u128 r;
    PS2_VU0J_VBC(mul, x, x, r, s, v);
    return r;
}

static __inline__ ps2_u128 mulz_1e84d0(ps2_u128 s, ps2_u128 v) {
    ps2_u128 r;
    PS2_VU0J_VBC(mul, z, x, r, s, v);
    return r;
}

static __inline__ ps2_u128 add_1e84d0(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_VBC(add, x, x, r, a, b);
    return r;
}

/* Moves the pair's centre to the weighted average of both ground positions and derives the ground velocity. */
void func_001E84D0(s32 self, s32 vel, s32 pos, f32 wa, f32 wb) {
    f32 sum = wa + wb;

    if (divbad_1e84d0(1.0f, sum)) {
        ps2_u128 zero;
        PS2_MMI_ZERO_NV(zero);
        Q_1e84d0(pos, 0) = Q_1e84d0(W_1e84d0(self, 0), 0x3d0);
        Q_1e84d0(vel, 0) = zero;
    } else {
        ps2_u128 a, b, k, pq, vq;

        sum = 1.0f / sum;
        a = splat_1e84d0(wa);
        b = splat_1e84d0(wb);
        k = splat_1e84d0(sum);
        {
            ps2_u128 m = mulx_1e84d0(a, Q_1e84d0(self, 0x10b0));
            ps2_u128 w = mulx_1e84d0(b, Q_1e84d0(W_1e84d0(self, 0), 0x3d0));
            ps2_u128 t = add_1e84d0(w, m);
            ps2_u128 r;
            r = mulx_1e84d0(k, t);
            pq = Q_1e84d0(pos, 0);
            PS2_VU0J_VBCK_VF0(add, x, x, pq, r);
            Q_1e84d0(pos, 0) = pq;
        }
        {
            ps2_u128 m = mulz_1e84d0(a, Q_1e84d0(self, 0x10b0));
            ps2_u128 w = mulz_1e84d0(b, Q_1e84d0(W_1e84d0(self, 0), 0x3d0));
            ps2_u128 t = add_1e84d0(w, m);
            ps2_u128 r = mulx_1e84d0(k, t);
            PS2_VU0J_VBCK_VF0(add, x, z, pq, r);
            Q_1e84d0(pos, 0) = pq;
        }
        {
            ps2_u128 r = mulx_1e84d0(a, pq);
            vq = Q_1e84d0(vel, 0);
            PS2_VU0J_VBCK_VF0(add, x, x, vq, r);
            Q_1e84d0(vel, 0) = vq;
        }
        {
            ps2_u128 r = mulz_1e84d0(a, Q_1e84d0(pos, 0));
            PS2_VU0J_VBCK_VF0(add, x, z, vq, r);
            Q_1e84d0(vel, 0) = vq;
        }
    }
}
