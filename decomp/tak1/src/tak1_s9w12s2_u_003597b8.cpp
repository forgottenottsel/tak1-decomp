#include "ps2_types.h"

#if defined(__mips__)
#define AV1_REG register
#else
#define AV1_REG
#endif

#ifdef __cplusplus
extern "C" {
#endif

void av1_s9w12s2_003597b8(AV1_REG s32 *a0, AV1_REG s32 a1) {
    *a0 = a1;
}

#ifdef __cplusplus
}
#endif
