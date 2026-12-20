#ifndef OPENTAK_EE_MATH_H
#define OPENTAK_EE_MATH_H

/* Clean-room Emotion Engine math, alignment, and bounding helpers. */

#include "ps2_types.h"

#define OPENTAK_ALIGN_UP(val, align) \
    (((u32)(val) + ((u32)(align) - 1U)) & ~((u32)(align) - 1U))

#define OPENTAK_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define OPENTAK_MAX(a, b) (((a) > (b)) ? (a) : (b))
#define OPENTAK_CLAMP(v, lo, hi) \
    (((v) < (lo)) ? (lo) : (((v) > (hi)) ? (hi) : (v)))

static inline f32 ee_fabsf(f32 x) {
    return (x < 0.0f) ? -x : x;
}

static inline f32 ee_dot3(const OpenTakVec3 *a, const OpenTakVec3 *b) {
    return (a->x * b->x) + (a->y * b->y) + (a->z * b->z);
}

#endif /* OPENTAK_EE_MATH_H */
