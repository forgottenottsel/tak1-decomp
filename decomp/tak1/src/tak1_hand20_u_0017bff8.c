#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;  /* 0x40 */
} Actor;

typedef struct {
    u8 pad_00[0xc8];
    s32 actor;          /* 0xc8 */
} Script;

extern f32 av1_fn_002be0f8(s32 a0, s32 a1);
extern void av1_fn_002bdfe0(s32 a0, s32 a1, f32 f0);

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    f32 len;
    s32 bits;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(len, one);
    len = __builtin_sqrtf(len);
    PS2_FPU_MFC1(bits, len);
    return bits;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    return d;
}

static __inline__ ps2_u128 vec_normal(ps2_u128 v) {
    f32 len;
    PS2_FPU_MTC1(len, vec_len(v));
    return vec_scale(v, 1.0f / len);
}

/* Returns a vector to the script, lane by lane. */
static __inline__ void put_vec(s32 a0, s32 a1, ps2_u128 v) {
    f32 x;
    f32 y;
    f32 z;
    PS2_MMI_W0_F(x, v);
    av1_fn_002bdfe0(a0, a1, x);
    PS2_MMI_PROT3W_W1_NV(y, v);
    av1_fn_002bdfe0(a0, a1, y);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    av1_fn_002bdfe0(a0, a1, z);
}

static __inline__ void set_x(ps2_u128 *v, f32 x) { PS2_VU0J_SETI_K(x, *v, x); }
static __inline__ void set_y(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }
static __inline__ void set_z(ps2_u128 *v, f32 z) { PS2_VU0J_SETI_K(z, *v, z); }

/* Script op: a vector of length 2 from the actor towards a point read from the script (z, y, x). */
void func_0017BFF8(const Script *self, s32 args) {
    ps2_u128 point;
    ps2_u128 dir;
#if !defined(__mips__)
    point = PS2_U128_ZERO;
#endif
    set_z(&point, av1_fn_002be0f8(PS2_ADDR(self), args));
    set_y(&point, av1_fn_002be0f8(PS2_ADDR(self), args));
    set_x(&point, av1_fn_002be0f8(PS2_ADDR(self), args));
    dir = vec_sub(point, ((const Actor *)PS2_PTR(self->actor))->position);
    put_vec(PS2_ADDR(self), args, vec_scale(vec_normal(dir), 2.0f));
}
