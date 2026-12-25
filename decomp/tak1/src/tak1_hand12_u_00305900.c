#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 script, s32 ctx);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define U8AT(p, o) (*(u8 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Vector times a 3x3 matrix. */
static __inline__ ps2_u128 rotate(const f32 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

static __inline__ ps2_u128 with_x(ps2_u128 v, f32 f) { PS2_VU0J_SETI_K(x, v, f); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 f) { PS2_VU0J_SETI_K(y, v, f); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 f) { PS2_VU0J_SETI_K(z, v, f); return v; }

/* Script op: pops a local vector (z first) and stores it at 0x80 turned by the object's matrix. */
void func_00305900(s32 script, s32 ctx) {
    ps2_u128 v;
    s32 obj;

#if !defined(__mips__)
    v = PS2_U128_ZERO;
#endif
    v = with_z(v, av1_fn_002be0f8(script, ctx));
    v = with_y(v, av1_fn_002be0f8(script, ctx));
    v = with_x(v, av1_fn_002be0f8(script, ctx));
    obj = S32AT(script, 0xc8);
    QAT(obj, 0x80) = rotate((const f32 *)PS2_PTR(obj + 0x50), v);
}
