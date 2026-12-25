#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 thread, s32 stack);
extern s32 av1_fn_00136bf8(s32 players, ps2_u128 position, f32 *distance);
extern s32 av1_fn_002be8c8(s32 body, s32 a1);
extern s32 av1_gp_00421f38;
extern void av1_fn_002bdfe0(s32 thread, s32 stack, f32 value);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, squares);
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

/* `v` scaled by `factor`. */
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 factor) {
    vec_scale(&v, factor);
    return v;
}

static __inline__ s16 body_state(s32 self) { return av1_fn_002be8c8(S32AT(self, 0xa4), 1); }

/* The point 3 units from the object toward `target`. */
static __inline__ ps2_u128 step_toward(s32 self, ps2_u128 target) {
    ps2_u128 dir = vec_sub(target, QAT(self, 0x40));
    vec_normalize(&dir);
    return vec_add(QAT(self, 0x40), vec_scaled(dir, 3.0f));
}

/* Script op: pushes the nearest player's position at the object's height, held 3 units away when closer than that. */
void func_001740D8(s32 thread, s32 stack) {
    f32 distance;
    f32 reach;
    ps2_u128 target;
    s32 self;

    av1_fn_002be0f8(thread, stack);
    reach = 3.0f;
    av1_fn_002be0f8(thread, stack);
    av1_fn_002be0f8(thread, stack);
    self = S32AT(thread, 0xc8);
    target = QAT(av1_fn_00136bf8(av1_gp_00421f38, QAT(self, 0x40), &distance), 0x40);
    PS2_VU0J_VBCK_VF0(add, y, y, target, QAT(self, 0x40));
    if (distance < reach) {
        if (body_state(self) == 0x200 || body_state(self) == 0x300) {
            target = step_toward(self, target);
        } else if (distance < reach) {
            target = step_toward(self, target);
        }
    }
    av1_fn_002bdfe0(thread, stack, vec_z(target));
    av1_fn_002bdfe0(thread, stack, vec_y(target));
    av1_fn_002bdfe0(thread, stack, vec_x(target));
}
