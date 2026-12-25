#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0xc8];
    s32 object;          /* 0xc8 */
} Thread;

typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;   /* 0x40 */
    u8 body[0x10];       /* 0x50 */
} Object;

extern f32 av1_fn_002be0f8(void *thread, s32 stack); /* pops a number */
extern s32 av1_fn_00331c98(void *body, ps2_u128 direction, s32 a2, s32 a3, s32 t0);

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 sum, squares;
    PS2_VU0J_ACC(acc);
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_T(acc, squares);
    PS2_VU0J_MADDZK_T(sum, sum, acc, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}

static __inline__ ps2_u128 vec_unit(ps2_u128 v) {
    ps2_u128 scale, unit;
    f32 length;
    PS2_FPU_MTC1(length, vec_length(v));
    PS2_VU0J_QMTC2(scale, 1.0f / length);
    PS2_VU0J_VBC(mul, x, xyzw, unit, v, scale);
    return unit;
}

static __inline__ void set_x(ps2_u128 *v, f32 x) { PS2_VU0J_SETI_K(x, *v, x); }
static __inline__ void set_y(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }
static __inline__ void set_z(ps2_u128 *v, f32 z) { PS2_VU0J_SETI_K(z, *v, z); }

/* Script command: pops a number that it ignores and a point, and turns the thread's object to face that point. */
void func_0017BEF0(Thread *thread, s32 stack) {
    ps2_u128 target;
    Object *object;

#if !defined(__mips__)
    target = PS2_U128_ZERO; /* retail leaves the fourth lane unset */
#endif
    av1_fn_002be0f8(thread, stack);
    set_z(&target, av1_fn_002be0f8(thread, stack));
    set_y(&target, av1_fn_002be0f8(thread, stack));
    set_x(&target, av1_fn_002be0f8(thread, stack));
    object = (Object *)PS2_PTR(thread->object);
    av1_fn_00331c98(object->body, vec_unit(vec_sub(target, object->position)), 2, 1, 1);
}
