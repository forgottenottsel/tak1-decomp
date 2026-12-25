#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_001f6818(void *a0);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))

#define F32AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))

typedef union { f32 f; u32 u; } FloatBits;

static __inline__ u32 fexp_(f32 x) {
    FloatBits b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ u8 divbad_(f32 n, f32 d) {
    u32 e = fexp_(d);
    if (e != 0) return !(fexp_(n) < e + 0x7f);
    return 1;
}

static __inline__ ps2_u128 sub_(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 scale_(ps2_u128 v, f32 s) {
    ps2_u128 k;
    ps2_u128 r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

/* Root offset of entry i. */
static __inline__ ps2_u128 offset_(s32 a, s32 i) {
    ps2_u128 p;
    if (divbad_(1.0f, F32AT(a, 0x98))) {
        p = *(ps2_u128 *)PS2_PTR(i * 0x90 + S32AT(a, 0x54) + 0x30);
    } else {
        p = scale_(sub_(*(ps2_u128 *)PS2_PTR(i * 0x40 + S32AT(a, 0xc) + 0x30), *(ps2_u128 *)PS2_PTR(i * 0x90 + S32AT(a, 0x54) + 0x20)), 1.0f / F32AT(a, 0x98));
    }
    return p;
}

void func_001F6408(u8 *self) {
    if (self[0xd0] != 0) {
        *(s32 *)(void *)(self + 0xa8) = 0;
    } else {
        av1_fn_001f6818(self);
        { s32 root = *(s32 *)(void *)self;
        *(ps2_u128 *)PS2_PTR(root + 0x80) = offset_(*(s32 *)(void *)(self + 0xac) + 0x4a0, *(s16 *)(void *)(self + 0x94)); }
    }
}
