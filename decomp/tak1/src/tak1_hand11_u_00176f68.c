#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002be098(s32 thread, s32 stack);
extern f32 av1_fn_0037cdc8(f32 x, f32 z);
extern void av1_fn_001bad48(s32 obj, ps2_u128 position, f32 heading);
extern f32 av1_g_0042b860; /* pi / 180 */

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define U16AT(p, o) (*(u16 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Third row of a packed 3x3 rotation. */
static __inline__ ps2_u128 rot_forward(s32 rot) { return vec_make(F32AT(rot, 0x18), F32AT(rot, 0x1c), F32AT(rot, 0x20)); }

static __inline__ f32 to_radians(f32 degrees) { return degrees * av1_g_0042b860; }

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_T(acc, squares);
    PS2_VU0J_MADDZK_T(sum, sum, acc, squares);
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

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when num / den could overflow, or den is zero or denormal. */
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
    if (!division_overflows(1.0f, as_float(length))) {
        vec_scale(v, 1.0f / as_float(length));
    }
}

/* Heading that faces against a direction. */
static __inline__ f32 heading_away(const ps2_u128 *dir) { return av1_fn_0037cdc8(vec_x(*dir), vec_z(*dir)) + to_radians(180.0f); }

/* Script op: moves an object one unit in front of the calling object, facing it. */
void func_00176F68(s32 thread, s32 stack) {
    s32 self = S32AT(thread, 0xc8);
    s32 obj = av1_fn_002be098(thread, stack);
    ps2_u128 ahead = vec_add(rot_forward(self + 0x50), QAT(self, 0x40));
    ps2_u128 dir = vec_sub(ahead, QAT(self, 0x40));
    f32 heading = heading_away(&dir);

    vec_normalize(&dir);
    dir = vec_add(dir, QAT(self, 0x40));
    av1_fn_001bad48(obj, dir, heading);
}
