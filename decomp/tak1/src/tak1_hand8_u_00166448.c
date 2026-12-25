#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042c980[2]; /* kind of a character: value, mask */
extern s32 av1_fn_002be098(s32 script, s32 ctx);
extern s32 av1_fn_002bdfe0(s32 script, s32 ctx, f32 value);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define VEC_AT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))
#define MAT33_AT(p, o) ((const f32 *)PS2_PTR((p) + (o)))

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

/* Squared length. */
static __inline__ f32 vec_length2(ps2_u128 v) {
    ps2_u128 m;
    ps2_u128 one;
    s32 bits;
    f32 f;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, m, v, v);
    PS2_VU0J_ADDAY_MADDZK(one, m);
    PS2_VU0J_QMFC2(bits, one);
    PS2_FPU_MTC1(f, bits);
    return f;
}

/* Script function: pushes an object's position and its squared distance from the script's point; none gives 0, 0, 0, 10000. */
void func_00166448(s32 script, s32 ctx) {
    s32 object = av1_fn_002be098(script, ctx);

    if (object == 0 || ((S32_AT(object, 0) & av1_g_0042c980[1]) == av1_g_0042c980[0] && *(u8 *)PS2_PTR(object + 0x660))) {
        av1_fn_002bdfe0(script, ctx, 0.0f);
        av1_fn_002bdfe0(script, ctx, 0.0f);
        av1_fn_002bdfe0(script, ctx, 0.0f);
        av1_fn_002bdfe0(script, ctx, 10000.0f);
    } else {
        ps2_u128 at[1];
        ps2_u128 point;
        ps2_u128 position;
        f32 distance2;
#if !defined(__mips__)
        at[0] = PS2_U128_ZERO; /* retail leaves it unset */
#endif
        point = at[0];
        PS2_VU0J_SETI_K(x, point, F32_AT(script, 0x40));
        PS2_VU0J_SETI_K(y, point, F32_AT(script, 0x44));
        PS2_VU0J_SETI_K(z, point, F32_AT(script, 0x48));
        position = VEC_AT(object, 0x40);
        distance2 = vec_length2(vec_sub(point, position));
        av1_fn_002bdfe0(script, ctx, vec_x(position));
        av1_fn_002bdfe0(script, ctx, vec_y(position));
        av1_fn_002bdfe0(script, ctx, vec_z(position));
        av1_fn_002bdfe0(script, ctx, distance2);
    }
}
