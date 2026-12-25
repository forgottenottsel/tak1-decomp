#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 script, s32 context);
extern s32 av1_fn_002bdfe0(s32 script, s32 context, f32 value);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
/* State of the random number generator. */
extern u8 av1_g_0042cdf0[8];

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Actor;
typedef struct { u8 pad00[0xc8]; s32 actor; } Script;

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 amount) {
    ps2_u128 factor;
    ps2_u128 r;
    s32 bits = ((union { f32 f; s32 i; }){amount}).i;
    PS2_VU0J_QMTC2(factor, bits);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, factor);
    return r;
}
/* Length of v, returned as float bits. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 squares;
    PS2_VU0J_ACC(acc);
    s32 bits;
    f32 squared;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_T(acc, squares);
    PS2_VU0J_MADDZK_T(one, one, acc, squares);
    PS2_VU0J_QMFC2(bits, one);
    PS2_FPU_MTC1(squared, bits);
    return ((union { f32 f; s32 i; }){__builtin_sqrtf(squared)}).i;
}
static __inline__ ps2_u128 vec_normalize(ps2_u128 v) {
    f32 length;
    PS2_FPU_MTC1(length, vec_length(v));
    return vec_scale(v, 1.0f / length);
}

/* Script function: pops two sets of three values and returns a random push of 2 to 8 units from the actor towards the second one's x and z, at the actor's height. */
void func_0017F4D8(Script *self, s32 context) {
    ps2_u128 position = ((const Actor *)PS2_PTR(self->actor))->position;
    ps2_u128 push;
    f32 y;
    f32 z;
    f32 x;

    av1_fn_002be0f8(PS2_ADDR(self), context);
    av1_fn_002be0f8(PS2_ADDR(self), context);
    av1_fn_002be0f8(PS2_ADDR(self), context);
    z = av1_fn_002be0f8(PS2_ADDR(self), context);
    av1_fn_002be0f8(PS2_ADDR(self), context);
    x = av1_fn_002be0f8(PS2_ADDR(self), context);
    push = vec_normalize(vec_sub(vec_make(x, vec_y(position), z), position));
    push = vec_scale(push, av1_fn_002c5f90(av1_g_0042cdf0, 2.0f, 8.0f));
    x = vec_x(push);
    y = vec_y(push);
    z = vec_z(push);
    av1_fn_002bdfe0(PS2_ADDR(self), context, x);
    av1_fn_002bdfe0(PS2_ADDR(self), context, y);
    av1_fn_002bdfe0(PS2_ADDR(self), context, z);
}
