#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 v; } Flag;
typedef struct { u8 pad0000[0xfec]; u8 is_active; u8 pad0fed[0x43]; u8 is_held; } Controls;
typedef struct { u8 pad000[0x318]; s32 current; } Attacks;
typedef struct { u8 pad0000[0x40]; ps2_u128 position; u8 pad0050[0x30]; ps2_u128 velocity; u8 pad0090[0x3db8]; s32 attacks; } Body;
typedef struct {
    s32 body;          /* 0x000 */
    u8 pad004[0x98];
    s32 controls;      /* 0x09c */
    u8 pad0a0[0x120];
    f32 delay;         /* 0x1c0 */
    u8 pad1c4[0xc];
    ps2_u128 goal;     /* 0x1d0 */
    u8 pad1e0[3];
    u8 has_goal;       /* 0x1e3 */
} State;

extern void av1_fn_001e32c0(void *state, s32 flags);
extern f32 av1_g_0043f9c0[];

#define BODY(self) ((Body *)PS2_PTR((self)->body))

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(sub, xyzw, a, a, b); return a; }
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 one, squares, sum;
    f32 length;
    s32 bits;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 as_float(s32 bits) {
    f32 f;
    PS2_BITS_F32(f, bits);
    return f;
}
static __inline__ u32 exponent(f32 f) { union { f32 f; u32 u; } b; b.f = f; return (b.u >> 23) & 0xff; }
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}
static __inline__ void vec_scale(ps2_u128 *v, f32 factor) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k);
}
/* Gives v length 1, unless it is too short for that. */
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!division_overflows(1.0f, as_float(length))) vec_scale(v, 1.0f / as_float(length));
}
static __inline__ void move_up(ps2_u128 *v, f32 by) {
    ps2_u128 q = *v, k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(add, y, x, k, k, q);
    PS2_VU0J_VBCK_VF0(add, x, y, q, k);
    *v = q;
}
static __inline__ s32 nonzero(s32 v) { return v != 0; }
static __inline__ u8 is_held(const Controls *controls) {
    Flag held;
    held.v = 0;
    if (controls->is_active) held.v = nonzero(controls->is_held);
    return held.v;
}

/* Pushes the body towards its goal at 7 units, a little upwards, unless a button holds it. */
void func_001E3078(State *self) {
    ps2_u128 push;
    if (is_held((const Controls *)PS2_PTR(self->controls))) return;
    if (((const Attacks *)PS2_PTR(BODY(self)->attacks))->current != 1) {
        if (self->has_goal) self->delay = av1_g_0043f9c0[0];
        av1_fn_001e32c0(self, 0);
    }
    push = vec_sub(self->goal, BODY(self)->position);
    vec_normalize(&push);
    move_up(&push, 0.6f);
    vec_scale(&push, 7.0f);
    BODY(self)->velocity = vec_add(BODY(self)->velocity, push);
}
