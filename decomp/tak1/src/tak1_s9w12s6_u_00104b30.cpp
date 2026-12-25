#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif

f32 av1_s9w12s6_00104b30(AV1_REG f32 a0) {
    f32 t0;
#if defined(__mips__)
    t0 = (const f32 &)(__builtin_fabsf(a0));
#else
    t0 = (a0 < 0.0f) ? -a0 : a0;
#endif
    return t0;
}

#ifdef __cplusplus
}
#endif
