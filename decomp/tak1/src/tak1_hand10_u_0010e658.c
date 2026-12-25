#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x2b0]; ps2_u128 origin; ps2_u128 right; ps2_u128 bottom; } Viewport;
typedef struct { u8 pad0[0x50]; f32 rotation[9]; } Camera;
typedef struct { u8 pad0[0x10]; f32 x; f32 y; } ScreenPoint;
extern s32 av1_g_0042820c;
extern void *av1_fn_002ae140(s32 index);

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

static __inline__ void set_x(ps2_u128 *v, f32 x) { ps2_u128 q = *v; PS2_VU0J_SETI_K(x, q, x); *v = q; }
static __inline__ void set_y(ps2_u128 *v, f32 y) { ps2_u128 q = *v; PS2_VU0J_SETI_K(y, q, y); *v = q; }
static __inline__ void copy_z(ps2_u128 *v, ps2_u128 from) { PS2_VU0J_VBCK_VF0(add, z, z, *v, from); }
static __inline__ ps2_u128 sub_x(ps2_u128 a, ps2_u128 b) { PS2_VU0J_VBC(sub, x, x, a, a, b); return a; }
static __inline__ ps2_u128 sub_y(ps2_u128 a, ps2_u128 b) { PS2_VU0J_VBC(sub, y, y, a, a, b); return a; }
static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }
static __inline__ ps2_u128 from_f32(f32 f) { ps2_u128 q; PS2_VU0J_QMTC2(q, f); return q; }
static __inline__ void move_x(ps2_u128 *v, f32 by) { ps2_u128 d = from_f32(by); PS2_VU0J_VBC(sub, x, x, d, *v, d); PS2_VU0J_VBCK_VF0(add, x, x, *v, d); }
static __inline__ void move_y(ps2_u128 *v, f32 by) { ps2_u128 d = from_f32(by), n; PS2_VU0J_VBC(sub, x, y, d, *v, d); PS2_VU0J_VBC_VF0(add, y, x, n, d); PS2_VU0J_VBCK_VF0(add, x, y, *v, n); }
static __inline__ void scale_y(ps2_u128 *v, f32 by) { ps2_u128 k = from_f32(by); PS2_VU0J_VBC(mul, y, x, k, k, *v); PS2_VU0J_VBCK_VF0(add, x, y, *v, k); }
static __inline__ ps2_u128 vec_pack(f32 x, f32 y, f32 z) { ps2_u128 q; PS2_MMI_PEXTLW_NV(q, z, x); PS2_MMI_PEXTLW_NV(q, y, q); return q; }
static __inline__ ps2_u128 rotate(const f32 *m, ps2_u128 v) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vec_pack(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

/* Turns a screen point into a unit view direction in world space. */
ps2_u128 func_0010E658(const ScreenPoint *self) {
    ps2_u128 direction;
    f32 width, height;
    const Viewport *view = (const Viewport *)av1_fn_002ae140(0);
    height = lane_y(sub_y(view->bottom, view->right));
    width = lane_x(sub_x(view->right, view->origin));
    set_x(&direction, self->x * width);
    set_y(&direction, self->y * height);
    copy_z(&direction, view->origin);
    move_x(&direction, width * 0.5f);
    move_y(&direction, height * 0.5f);
    scale_y(&direction, -1.0f);
    direction = rotate(((const Camera *)PS2_PTR(av1_g_0042820c))->rotation, direction);
    vec_normalize(&direction);
    return direction;
}
