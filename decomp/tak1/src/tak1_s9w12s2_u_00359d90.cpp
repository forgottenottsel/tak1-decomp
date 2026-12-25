#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern s32 av1_s9w12s2_fn_00359f90(s32 a0, s32 a1);

s32 av1_s9w12s2_00359d90(AV1_REG s32 a0, AV1_REG s32 a1) {
    return av1_s9w12s2_fn_00359f90(a0, a1);
}

#ifdef __cplusplus
}
#endif
