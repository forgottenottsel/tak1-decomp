#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A ball that things can touch; they are kept in a list. */
typedef struct {
    u8 pad_0000[0x4];
    s32 next;
    u8 pad_0008[0x8];
    ps2_u128 place;
    u8 pad_0020[0xb0];
    f32 radius;
    u8 pad_00d4[0x20];
    u8 kind;
    u8 pad_00f5[0x3];
    s32 flags;
} Ball;

typedef struct {
    u8 pad_0000[0x1c];
    s32 first;
} Balls;

/* How far two points are from each other, as the bits of a float. */
static __inline__ s32 distance_bits(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 ones;
    ps2_u128 way;
    PS2_VU0J_ACC(acc);
    s32 bits, result;
    f32 length;
    PS2_VU0J_ONE(ones);
    PS2_VU0J_V3(sub, xyzw, way, *a, *b);
    PS2_VU0J_V3(mul, xyzw, way, way, way);
    PS2_VU0J_ADDAY_H(acc, way);
    PS2_VU0J_MADDZ_H(way, ones, acc, way);
    PS2_VU0J_QMFC2(bits, way);
    PS2_FPU_MTC1(length, bits);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(result, length);
    return result;
}

/* Do two balls touch. */
static __inline__ s32 touch(const ps2_u128 *a, f32 a_radius, const ps2_u128 *b, f32 b_radius) {
    f32 apart;
    PS2_FPU_MTC1(apart, distance_bits(a, b));
    return apart < a_radius + b_radius;
}

/* Is a place close to a ball of the first kind. */
s32 func_0014E660(const Balls *self, ps2_u128 place) {
    s32 next = self->first;
    while (next) {
        const Ball *ball = (const Ball *)PS2_PTR(next);
        next = ball->next;
        if ((ball->flags & 1) && ball->kind == 1) {
            u8 is_near = touch(&ball->place, ball->radius * 0.1f, &place, ball->radius * 0.25f);
            if (is_near) return 1;
        }
    }
    return 0;
}
