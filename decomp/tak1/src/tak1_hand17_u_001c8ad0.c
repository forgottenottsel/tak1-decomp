#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x18]; s16 velocity_delta; s16 pad1a; s32 velocity; } Methods;
typedef struct { u8 pad00[0x14]; s32 methods; } Path;

extern s32 av1_fn_001c8948(const void *path, f32 time); /* finds the path that follows */

static __inline__ f32 as_float(s32 bits) { f32 f; PS2_FPU_MTC1(f, bits); return f; }
static __inline__ s32 float_bits(f32 f) { s32 bits; PS2_FPU_MFC1(bits, f); return bits; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 factor) { ps2_u128 k; PS2_VU0J_QMTC2(k, factor); PS2_VU0J_VBC(mul, x, xyzw, v, v, k); return v; }
static __inline__ ps2_u128 vec_divided(ps2_u128 v, f32 by) { return vec_scaled(v, 1.0f / as_float(float_bits(by))); }
static __inline__ ps2_u128 path_velocity(s32 address, f32 time) {
    const Methods *methods = (const Methods *)PS2_PTR(((const Path *)PS2_PTR(address))->methods);
    return PS2_CALLFN(ps2_u128, (s32, f32), methods->velocity)(address + methods->velocity_delta, time);
}

/* The velocity at a time where two paths blend: the mean of both. */
ps2_u128 func_001C8AD0(s32 path, f32 time) {
    s32 next = av1_fn_001c8948(PS2_PTR(path), time);
    ps2_u128 velocity = path_velocity(path, time);
    return vec_divided(vec_add(velocity, path_velocity(next, time)), 2.0f);
}
