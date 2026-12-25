#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad00[0x40]; ps2_u128 position; } Actor;
typedef struct { u8 pad00[0xc8]; s32 actor; } Script;
typedef struct { s32 pad00[2]; f32 seconds; } Result;

extern "C" {
extern f32 av1_fn_002be0f8(s32 script, s32 stack); /* pops a number */
extern s32 av1_fn_002be098(s32 script, s32 stack); /* pops an address */
}

/* A number kept in the first lane of a vector. */
static __inline__ ps2_u128 number(f32 x) { ps2_u128 q; PS2_FPU_MFC1_Q(q, x); return q; }
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_V3(sub, xyzw, d, a, b); return d; }
static __inline__ f32 length(ps2_u128 v) {
    ps2_u128 one, square, sum;
    PS2_VU0J_ACC(acc);
    f32 total, root;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, square, v, v);
    PS2_VU0J_ADDAY_H(acc, square);
    PS2_VU0J_MADDZ_H(sum, one, acc, square);
    PS2_VU0J_QMFC2(total, sum);
    PS2_FPU_SQRT_S(root, total);
    return lane_x(number(root));
}
static __inline__ ps2_u128 load(const Vec3 *at) { ps2_u128 v; PS2_MMI_LOAD_UNALIGNED(v, at); return v; }

/* Script function: how long the actor needs to a point at a speed. */
extern "C" void func_00172790(s32 script, s32 stack) {
    f32 speed = av1_fn_002be0f8(script, stack);
    const Vec3 *point = (const Vec3 *)PS2_PTR(av1_fn_002be098(script, stack));
    Result *result = (Result *)PS2_PTR(av1_fn_002be098(script, stack));
    const Actor *actor = (const Actor *)PS2_PTR(((const Script *)PS2_PTR(script))->actor);
    result->seconds = length(minus(load(point), actor->position)) / speed;
}
